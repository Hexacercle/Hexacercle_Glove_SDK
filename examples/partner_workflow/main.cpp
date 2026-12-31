#include "../sample_session.h"
#include <thread>

int main(int argc, char** argv) {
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
    if (!hex_partner_get_status(session.partner, &status)) return 1;
    if (options.selfTest) {
        HexPartnerEvent event{};
        event.struct_size = sizeof(event);
        const int result = hex_partner_get_event(session.partner, 0, &event);
        std::cout << "Offline phase=" << status.phase << ", event result=" << result << '\n';
        return status.phase == HEX_PARTNER_STOPPED && result == 2 ? 0 : 1;
    }

    using Clock = std::chrono::steady_clock;
    auto start = Clock::now();
    if (!hex_partner_connect(session.partner, 0)) return 1;
    uint32_t cursor = 0, observed = 0;
    for (int64_t now = 0; now < 10000; now = SampleSession::elapsedMs(start)) {
        const int updated = hex_partner_tick(session.partner, now);
        if (!hex_partner_get_status(session.partner, &status)) return 1;
        if (!updated) {
            std::cerr << "Partner update failed, phase=" << status.phase << ", error=" << status.last_error << std::endl;
            return 1;
        }
        observed |= status.fresh_hand_mask;
        HexPartnerEvent event{};
        event.struct_size = sizeof(event);
        for (int result; (result = hex_partner_get_event(session.partner, cursor, &event)) != 2;) {
            if (result != 1) return 1;
            cursor = event.sequence;
            std::cout << "event=" << event.kind << " sequence=" << event.sequence
                      << " operation=" << event.operation_sequence << " error=" << event.error << '\n';
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(16));
    }
    HexPartnerTiming timing{};
    timing.struct_size = sizeof(timing);
    if (hex_partner_get_timing(session.partner, &timing)) {
        std::cout << "observedHz left=" << timing.observed_hz[0] << " right=" << timing.observed_hz[1] << '\n';
    }
    std::cout << "phase=" << status.phase << " error=" << status.last_error
              << " portErrorStage=" << status.port_error_stage << " osError=" << status.platform_error_code
              << " profileLoaded=" << status.profile_loaded << " observedHands=" << observed << '\n';
    hex_partner_disconnect(session.partner);
    return observed ? 0 : 1;
}
