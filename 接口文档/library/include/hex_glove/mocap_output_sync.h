#pragma once
#include "hex_glove/hex_mocap_api.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Output-only resampling of completed solved poses. All calls on one mocap
 * session, including update and these getters, must be serialized by the caller.
 * A single frame contains both hands at one HOST_SOLVE target time. This is not
 * a hardware sampling clock and does not change input/calibration freshness.
 * The session starts disabled. config_init supplies an enabled 120 Hz preset.
 * delay_us: 8000..100000; output_hz: 1..240; max_gap_us: 1000..250000;
 * stale_us: max(max_gap_us,delay_us)..1000000; queue_capacity: 1..1024.
 */
typedef struct HexMocapOutputSyncConfig {
    uint32_t struct_size, version, enabled, output_hz;
    uint32_t delay_us, max_gap_us, stale_us, queue_capacity;
} HexMocapOutputSyncConfig;

enum HexMocapOutputSyncTimeDomain {
    HEX_MOCAP_OUTPUT_HOST_SOLVE = 1,
    HEX_MOCAP_OUTPUT_OFFLINE_CALLER = 2 /* update_frame caller timeline, for replay. */
};
enum HexMocapOutputSyncInvalidReason {
    HEX_MOCAP_OUTPUT_VALID = 0,
    HEX_MOCAP_OUTPUT_WARMUP = 1,
    HEX_MOCAP_OUTPUT_NO_BEFORE = 2,
    HEX_MOCAP_OUTPUT_NO_AFTER = 3,
    HEX_MOCAP_OUTPUT_GAP = 4,
    HEX_MOCAP_OUTPUT_STALE = 5,
    HEX_MOCAP_OUTPUT_NOT_TRACKED = 6,
    HEX_MOCAP_OUTPUT_GEOMETRY = 7
};

typedef struct HexMocapOutputSyncFrame {
    uint32_t struct_size, version;
    uint64_t sequence; /* Synthetic output identity, never a sensor sequence. */
    int64_t target_timestamp_us, published_timestamp_us;
    uint32_t time_domain, valid_hand_mask, interpolated_hand_mask, held_hand_mask;
    int64_t source_solve_before_us[2], source_solve_after_us[2];
    /* Source metadata from each hand's AFTER endpoint: L root, L tip, R root,
     * R tip. Legacy input currently has millisecond receive resolution expressed
     * in microseconds. These are host receive times, never device sample times. */
    int64_t source_receive_us[4];
    uint32_t source_sequence[4], source_generation[2], invalid_reason[2];
    HexMocapDisplayPose pose[2];
} HexMocapOutputSyncFrame;

typedef struct HexMocapOutputSyncStats {
    uint32_t struct_size, version;
    uint64_t generated_frames, valid_pair_frames, valid_hand_frames[2];
    uint64_t invalid_frames, dropped_frames, skipped_ticks, resets;
    int64_t first_target_timestamp_us, last_target_timestamp_us;
    uint32_t queued_frames, history_samples[2], reserved;
} HexMocapOutputSyncStats;

HEX_GLOVE_API uint32_t hex_mocap_output_sync_get_revision(void);
HEX_GLOVE_API int hex_mocap_output_sync_config_init(HexMocapOutputSyncConfig* config);
HEX_GLOVE_API int hex_mocap_set_output_sync_config(HexMocapHandle handle, const HexMocapOutputSyncConfig* config);
HEX_GLOVE_API int hex_mocap_get_output_sync_config(HexMocapHandle handle, HexMocapOutputSyncConfig* config);
/* update() produces due grid ticks. Getters never run the solver or advance its
 * calibration. 0 means invalid arguments/no published frame/empty queue;
 * 1 may contain invalid hands: inspect valid_hand_mask and invalid_reason.
 * Version 1 never extrapolates or holds a pose as a new valid measurement.
 * valid_hand_mask describes temporal/pose validity, not a new hardware sample.
 * Repeated latest reads return the same output sequence. A slow consumer may
 * miss output ticks; the queue and skipped/dropped counters expose that fact. */
HEX_GLOVE_API int hex_mocap_get_output_sync_frame(HexMocapHandle handle, HexMocapOutputSyncFrame* frame);
HEX_GLOVE_API int hex_mocap_try_dequeue_output_sync_frame(HexMocapHandle handle, HexMocapOutputSyncFrame* frame);
HEX_GLOVE_API int hex_mocap_get_output_sync_stats(HexMocapHandle handle, HexMocapOutputSyncStats* stats);
HEX_GLOVE_API int hex_mocap_reset_output_sync(HexMocapHandle handle);

#ifdef __cplusplus
}
#endif
