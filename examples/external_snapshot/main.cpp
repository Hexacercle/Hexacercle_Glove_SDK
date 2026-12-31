#include "../sample_session.h"
#include "hex_glove/hex_pipeline_api.h"
#include <locale>
#include <thread>

static void writeRotation(const HexQuat (&joints)[21]) {
    std::cout << '[';
    for (int i = 0; i < 21; ++i) {
        if (i) std::cout << ',';
        const auto& q = joints[i];
        std::cout << '[' << q.x << ',' << q.y << ',' << q.z << ',' << q.w << ']';
    }
    std::cout << ']';
}

int main(int argc, char** argv) {
    std::cout.imbue(std::locale::classic());
    SampleOptions options;
    if (!parseOptions(argc, argv, options)) {
        usage(argv[0]);
        return 2;
    }
    SampleSession session;
    if (!session.initialize() || !session.configure(options)) {
        std::cerr << "Unable to create the SDK session or import the calibration profile.\n";
        return 1;
    }
    HexPartnerStatus status{};
    status.struct_size = sizeof(status);
    if (options.selfTest) return hex_partner_get_status(session.partner, &status) ? 0 : 1;

    auto start = std::chrono::steady_clock::now();
    if (!hex_partner_connect(session.partner, 0)) return 1;
    bool emitted = false;
    uint32_t known = 0, lastSequence[2]{};
    constexpr uint32_t allJoints = 0x1fffff;
    constexpr uint32_t movingJoints = allJoints ^ ((1u<<4)|(1u<<8)|(1u<<12)|(1u<<16)|(1u<<20));
    for (int64_t now = 0; now < 10000; now = SampleSession::elapsedMs(start)) {
        const int updated = hex_partner_tick(session.partner, now);
        if (!hex_partner_get_status(session.partner, &status)) return 1;
        if (!updated) {
            std::cerr << "Partner update failed, phase=" << status.phase << ", error=" << status.last_error << std::endl;
            return 1;
        }
        for (int hand = 0; hand < 2; ++hand) {
            const auto bit = 1u << hand;
            if (!(status.fresh_hand_mask & bit)) continue;
            HexMocapDisplayPose pose{};
            pose.struct_size = sizeof(pose);
            if (!hex_mocap_get_display_pose(session.mocap, hand, &pose) ||
                pose.valid_mask != allJoints || (pose.tracked_mask & movingJoints) != movingJoints ||
                ((known & bit) && lastSequence[hand] == pose.frame_sequence)) continue;
            known |= bit;
            lastSequence[hand] = pose.frame_sequence;
            std::cout << "{\"hand\":" << hand << ",\"timestamp_ms\":" << pose.timestamp_ms
                      << ",\"frame_sequence\":" << pose.frame_sequence << ",\"valid_mask\":" << pose.valid_mask
                      << ",\"tracked_mask\":" << pose.tracked_mask << ",\"local_rotation\":";
            writeRotation(pose.local_rotation);
            std::cout << ",\"world_rotation\":";
            writeRotation(pose.world_rotation);
            HexAnglesSnapshot angles{};
            angles.struct_size = sizeof(angles);
            if (hex_mocap_get_precise_angles(session.mocap, hand, &angles) &&
                angles.calibrated && angles.valid_mask && angles.frame_sequence == pose.frame_sequence) {
                std::cout << ",\"angle_valid_mask\":" << angles.valid_mask << ",\"angles_deg\":[";
                for (unsigned i = 0; i < 5; ++i) {
                    if (i) std::cout << ',';
                    const auto& f = angles.finger[i];
                    if (angles.valid_mask & (1u << i)) std::cout << '[' << f[0] << ',' << f[1] << ',' << f[2] << ',' << f[3] << ']';
                    else std::cout << "null";
                }
                std::cout << ']';
            }
            std::cout << "}\n" << std::flush;
            emitted = true;
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(16));
    }
    if (!emitted) {
        std::cerr << "No tracked pose. phase=" << status.phase << " error=" << status.last_error << '\n';
    }
    return emitted ? 0 : 1;
}
