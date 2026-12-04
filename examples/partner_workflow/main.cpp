#include "hex_glove/hex_partner_api.h"
#include "hex_glove/hex_hardware_info_api.h"
#include "hex_glove/hex_glove_source_id.h"
#include <chrono>
#include <cerrno>
#include <climits>
#include <cstdlib>
#include <cstdio>
#include <cstring>
#include <thread>

static int64_t now_ms() {
    using namespace std::chrono;
    return duration_cast<milliseconds>(steady_clock::now().time_since_epoch()).count();
}

static void print_status(const HexPartnerStatus& s) {
    static const char* const phases[] = {"stopped", "searching", "connecting", "waiting_data",
        "streaming", "data_interrupted", "retrying", "failed", "stream_paused"};
    std::fprintf(stderr,
        "phase=%u(%s) port=%s online=%u fresh=%u streaming=%u profile=%u attempts=%u failures=%u\n"
        "  last_error=%u(%s) port_error_stage=%u platform_error_code=%u "
        "operation_sequence=%u operation_kind=%u operation_state=%u operation_error=%u(%s)\n",
        s.phase, s.phase < sizeof(phases)/sizeof(phases[0]) ? phases[s.phase] : "unknown",
        s.port_utf8, s.online_hand_mask, s.fresh_hand_mask, s.streaming_hand_mask,
        s.profile_loaded, s.attempts, s.failures, s.last_error, hex_partner_error_string(s.last_error),
        s.port_error_stage, s.platform_error_code, s.operation_sequence, s.operation_kind,
        s.operation_state, s.operation_error, hex_partner_error_string(s.operation_error));
}

int main(int argc, char** argv) {
    const bool wired = argc > 1 && std::strcmp(argv[1], "--wired") == 0;
    const int first_option = wired ? 5 : 3;
    if (argc < first_option) {
        std::fprintf(stderr, "Usage: partner_workflow PORT|auto PROFILE_DIR [options]\n"
                             "       partner_workflow --wired LEFT_PORT RIGHT_PORT PROFILE_DIR [options]\n"
                             "Options: [--r] [--hand left|right|both] [--seconds positive_integer]\n"
                             "Exit 0: observed fresh data and still streaming; requested R also completed.\n"
                             "Exit 1: usage; 2-6: SDK call; 7: stream unavailable; 8: R; 9: disconnect.\n");
        return 1;
    }
    int seconds = 30;
    bool request_r = false;
    uint32_t r_hand_mask = 3;
    for (int i = first_option; i < argc; ++i) {
        if (!std::strcmp(argv[i], "--r")) request_r = true;
        else if (!std::strcmp(argv[i], "--hand") && i + 1 < argc) {
            const char* side = argv[++i];
            r_hand_mask = !std::strcmp(side, "left") ? 1u : !std::strcmp(side, "right") ? 2u :
                          !std::strcmp(side, "both") ? 3u : 0u;
            if (!r_hand_mask) { std::fprintf(stderr, "Invalid --hand: %s\n", side); return 1; }
        }
        else if (!std::strcmp(argv[i], "--seconds") && i + 1 < argc) {
            char* end = nullptr;
            errno = 0;
            const long n = std::strtol(argv[++i], &end, 10);
            if (errno || *end || n < 1 || n > INT_MAX) {
                std::fprintf(stderr, "Expected a positive integer for --seconds\n"); return 1;
            }
            seconds = static_cast<int>(n);
        } else { std::fprintf(stderr, "Invalid or incomplete option: %s\n", argv[i]); return 1; }
    }
    HexPartnerConfig config{};
    config.struct_size = sizeof(config);
    if (!hex_partner_config_init(&config)) {
        std::fprintf(stderr, "hex_partner_config_init returned 0; check header/library versions\n"); return 2;
    }
    if (!wired && std::strcmp(argv[1], "auto")) {
        if (std::strlen(argv[1]) >= sizeof(config.preferred_port_utf8)) {
            std::fprintf(stderr, "Port name exceeds the SDK buffer\n"); return 1;
        }
        config.auto_detect = 0;
        std::snprintf(config.preferred_port_utf8, sizeof(config.preferred_port_utf8), "%s", argv[1]);
    }
    if (std::strlen(argv[first_option - 1]) >= sizeof(config.profile_dir_utf8)) {
        std::fprintf(stderr, "Profile directory exceeds the SDK buffer\n"); return 1;
    }
    std::snprintf(config.profile_dir_utf8, sizeof(config.profile_dir_utf8), "%s", argv[first_option - 1]);

    HexGloveHandle glove = hex_glove_create();
    HexMocapHandle mocap = glove ? hex_mocap_create(glove) : nullptr;
    HexExternalHandle snapshot = mocap ? hex_external_create(glove, mocap) : nullptr;
    HexPartnerHandle partner = nullptr;
    if (snapshot) {
        partner = wired ? hex_partner_create_wired(glove, mocap, snapshot, &config, argv[2], argv[3])
                        : hex_partner_create(glove, mocap, snapshot, &config);
    }
    if (!partner) {
        std::fprintf(stderr, "%s returned NULL; check SDK versions and port arguments\n",
            !glove ? "hex_glove_create" : !mocap ? "hex_mocap_create" : !snapshot ? "hex_external_create" :
            wired ? "hex_partner_create_wired" : "hex_partner_create");
        if (snapshot) hex_external_destroy(snapshot);
        if (mocap) hex_mocap_destroy(mocap);
        if (glove) hex_glove_destroy(glove);
        return 3;
    }
    int result = 0;
    if (!hex_partner_connect(partner, now_ms())) {
        std::fprintf(stderr, "hex_partner_connect returned 0\n"); result = 4;
    }
    uint32_t event_sequence = 0;
    uint32_t seen_fresh = 0;
    bool r_started = false, r_done = false;
    const int64_t deadline = now_ms() + int64_t(seconds) * 1000;
    HexPartnerStatus status{};
    status.struct_size = sizeof(status);
    for (uint64_t tick = 0; !result && now_ms() < deadline; ++tick) {
        // tick 管理搜索、自动重连、姿态更新及 R 进度；由同一线程调用。
        if (!hex_partner_tick(partner, now_ms())) {
            std::fprintf(stderr, "hex_partner_tick returned 0\n"); result = 5;
        }
        if (!hex_partner_get_status(partner, &status)) {
            std::fprintf(stderr, "hex_partner_get_status returned 0\n"); if (!result) result = 6; break;
        }
        HexPartnerEvent event{};
        event.struct_size = sizeof(event);
        int event_rc;
        while ((event_rc = hex_partner_get_event(partner, event_sequence, &event)) == 1) {
            if (event.sequence - event_sequence > 1)
                std::fprintf(stderr, "Event history gap after sequence %u; read current status\n", event_sequence);
            event_sequence = event.sequence;
            std::fprintf(stderr, "event_sequence=%u event=%u operation_sequence=%u error=%u(%s) message=%s\n",
                         event_sequence, event.kind, event.operation_sequence, event.error,
                         hex_partner_error_string(event.error), event.message_utf8);
        }
        if (event_rc != 2) { // 2 表示读完；0 表示调用失败。
            std::fprintf(stderr, "hex_partner_get_event returned %d\n", event_rc); if (!result) result = 6;
        }
        if (result) break;
        seen_fresh |= status.fresh_hand_mask;
        if (tick % 20 == 0) {
            print_status(status);
            char receiver_id[7]{};
            std::fprintf(stderr, "  receiver_id=%s left_code=%s right_code=%s\n", wired ? "wired" :
                    (hex_glove_get_device_id(glove, receiver_id, sizeof(receiver_id)) ? receiver_id : "waiting"),
                status.device_code[0], status.device_code[1]);
        }

        // 双手同时 R 需要两只手均在持续输出；单手只传对应的一位。
        if (request_r && !r_started && (status.streaming_hand_mask & r_hand_mask) == r_hand_mask) {
            r_started = hex_partner_calibration_begin(partner, r_hand_mask,
                        HEX_PARTNER_CALIBRATION_R, 1.f) != 0;
            if (!r_started) {
                std::fprintf(stderr, "hex_partner_calibration_begin returned 0 for hand_mask=%u\n", r_hand_mask);
                result = 8; break;
            }
        }
        if (r_started && !r_done) {
            HexPartnerCalibrationStatus calib{};
            calib.struct_size = sizeof(calib);
            if (!hex_partner_get_calibration(partner, &calib)) {
                std::fprintf(stderr, "hex_partner_get_calibration returned 0\n"); result = 6; break;
            }
            if (tick % 20 == 0 || calib.result != HEX_PARTNER_CALIBRATION_RUNNING)
                std::fprintf(stderr, "R result=%u state=%u progress=%.0f%% error=%u(%s)\n",
                    calib.result, calib.r_state, calib.r_progress * 100.f, calib.error, hex_partner_error_string(calib.error));
            r_done = calib.result == HEX_PARTNER_CALIBRATION_SUCCEEDED;
            if (calib.result == HEX_PARTNER_CALIBRATION_ERROR || calib.result == HEX_PARTNER_CALIBRATION_CANCELLED) {
                result = 8; break;
            }
        }

        // 同一 tick 已缓存骨骼与角度；fresh 位阻止把旧帧当成新数据。
        HexExternalFrame frame{};
        frame.struct_size = sizeof(frame);
        if (status.streaming_hand_mask) {
            if (!hex_external_get_frame(snapshot, &frame)) {
                HexExternalErrorInfo error{}; error.struct_size = sizeof(error);
                std::fprintf(stderr, "hex_external_get_frame returned 0\n");
                if (hex_external_get_last_error(snapshot, &error))
                    std::fprintf(stderr, "external_error=%u(%s)\n", error.code, error.message_utf8);
                result = 6; break;
            }
            for (int hand = 0; hand < 2; ++hand) if (frame.fresh_hand_mask & frame.tracked_hand_mask & (1u << hand)) {
                const auto& pose = frame.pose[hand];
                if (tick % 20 == 0 && (pose.tracked_mask & 1u)) {
                    char source_id[HEX_GLOVE_SOURCE_ID_CAPACITY]{};
                    const int id_rc = hex_glove_get_logical_source_id(glove, hand, source_id, sizeof(source_id));
                    std::printf("hand=%d source_id=%s source_id_rc=%d seq=%u timestamp_ms=%lld tracked_mask=%u palm=(%.3f,%.3f,%.3f)\n",
                        hand, id_rc == HEX_GLOVE_SOURCE_ID_OK ? source_id : "", id_rc,
                        pose.frame_sequence, static_cast<long long>(pose.timestamp_ms),
                        pose.tracked_mask, pose.world_position[0].x,
                        pose.world_position[0].y, pose.world_position[0].z);
                }
            }
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(50));
    }
    if (!result && !(seen_fresh & status.streaming_hand_mask)) {
        std::fprintf(stderr, "No active hand with fresh data at deadline; seen_fresh_mask=%u\n", seen_fresh);
        result = 7;
    } else if (!result && request_r && !r_done) {
        std::fprintf(stderr, "R incomplete at deadline; requested_hand_mask=%u started=%d\n", r_hand_mask, int(r_started));
        result = 8;
    }
    // 断开会改变最近操作与状态；先保留最终诊断。
    if (hex_partner_get_status(partner, &status)) print_status(status);
    else { std::fprintf(stderr, "Final hex_partner_get_status returned 0\n"); if (!result) result = 6; }
    if (request_r && result == 8) {
        // 若 partner 拒绝开始，本次可能并未进入底层 R；保留的诊断可能属于之前的尝试。
        HexMocapRCaptureDiagnostic d{}; d.struct_size = sizeof(d); d.version = 1;
        if (!r_started) std::fprintf(stderr, "R did not start; the latest native attempt may be earlier or empty\n");
        if (hex_mocap_get_r_capture_diagnostic(mocap, &d))
            std::fprintf(stderr, "R attempt=%u stage=%d reason=%d failed_hand=%d samples=%u inliers=%u\n",
                d.attempt, d.stage, d.reason, d.failed_hand, d.samples, d.inliers);
        else std::fprintf(stderr, "hex_mocap_get_r_capture_diagnostic returned 0\n");
    }
    if (!hex_partner_disconnect(partner)) {
        std::fprintf(stderr, "hex_partner_disconnect returned 0\n");
        if (hex_partner_get_status(partner, &status)) print_status(status);
        if (!result) result = 9;
    }
    hex_partner_destroy(partner);
    hex_external_destroy(snapshot);
    hex_mocap_destroy(mocap);
    hex_glove_destroy(glove);
    return result;
}
