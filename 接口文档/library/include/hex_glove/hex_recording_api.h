#pragma once
#include "hex_glove/hex_mocap_api.h"
#include "hex_glove/hex_pressure_api.h"
#include "hex_glove/hex_angles_api.h"

#ifdef __cplusplus
extern "C" {
#endif

/** HXR1 stores explicit little-endian fields, never a native struct dump.
 * All handles are single-thread owned. Paths/metadata are UTF-8. Existing files
 * are never overwritten. Query strings/blobs return required bytes (including
 * NUL for strings); too-small buffers are left unchanged. Failure returns 0.
 */
typedef struct HexRecordingSession* HexRecordingHandle;
typedef struct HexReplaySession* HexReplayHandle;
typedef struct HexBroadcastSession* HexBroadcastHandle;

enum { HEX_RECORDING_FRAME_VERSION = 1,
    HEX_RECORDING_LEFT_DISPLAY = 1, HEX_RECORDING_RIGHT_DISPLAY = 2,
    HEX_RECORDING_LEFT_FK = 4, HEX_RECORDING_RIGHT_FK = 8 };

typedef struct HexRecordingDisplayHand {
    float world_xyzw[84];
    float world_xyz[63];
    float local_xyzw[84];
    float local_xyz[63];
    float scale[21];
    float local_scale_xyz[63];
    float world_scale_xyz[63];
    float world_matrix[21][16]; /**< Column-major; preserves scaled-parent FK exactly. */
} HexRecordingDisplayHand;

typedef struct HexRecordingFrame {
    uint32_t struct_size;
    uint32_t version;
    int64_t utc_timestamp_ms; /**< UTC Unix milliseconds; 0 means unavailable. */
    uint32_t display_flags; /**< Separate validity bits for rotations and FK positions. */
    HexMocapInputFrame input; /**< Original SDK input; timestamp is monotonic, not UTC. */
    HexSkeletonPose skeleton;
    HexJointAngles angles;
    HexRecordingDisplayHand display[2];
} HexRecordingFrame;

typedef struct HexRecordingInfo {
    uint32_t struct_size;
    uint32_t format_version;
    uint64_t frame_count;
    uint64_t event_count;
    int64_t first_timestamp_ms;
    int64_t last_timestamp_ms;
    int64_t duration_ms;
    uint32_t closed; /**< Recorder stopped / replay file has a verified end marker. */
    uint32_t failed;
} HexRecordingInfo;

typedef struct HexRecordingEventInfo {
    uint32_t struct_size;
    uint32_t type; /**< 1 = complete SDK profile blob, 2 = UTF-8 annotation, 3 = typed pressure frame. */
    int64_t timestamp_ms;
    uint32_t payload_bytes;
} HexRecordingEventInfo;

typedef struct HexRecordingPressureFrame {
    uint32_t struct_size;
    uint32_t version;
    int64_t utc_timestamp_ms;
    HexPressureSnapshot snapshot;
    HexPressureCalibration calibration;
    uint32_t has_tare;
    uint8_t tare_adc[256];
} HexRecordingPressureFrame;

typedef struct HexReplayState {
    uint32_t struct_size;
    uint32_t playing;
    uint32_t ended;
    uint32_t loop;
    uint64_t frame_index;
    double position_ms; /**< Relative to the first frame, not Unix time. */
    double speed;
} HexReplayState;

/** Snapshot after a successful mocap update, with caller-supplied UTC clock. */
HEX_GLOVE_API int hex_recording_capture_frame(HexMocapHandle mocap, int64_t utc_timestamp_ms, HexRecordingFrame* frame);
HEX_GLOVE_API HexRecordingHandle hex_recording_open(const char* path_utf8, const char* metadata_utf8, const void* profile, uint32_t profile_bytes);
HEX_GLOVE_API int hex_recording_append_frame(HexRecordingHandle recording, const HexRecordingFrame* frame);

/** Writes/verifies stream completion and closes file; returns failure for IO errors. */
HEX_GLOVE_API int hex_recording_stop(HexRecordingHandle recording);
HEX_GLOVE_API int hex_recording_get_info(HexRecordingHandle recording, HexRecordingInfo* info);
/** Always releases resources; call stop first to observe final IO errors. */
HEX_GLOVE_API void hex_recording_destroy(HexRecordingHandle recording);

/** Strict open: rejects incomplete, truncated, corrupt, oversized, and future formats. */
HEX_GLOVE_API HexReplayHandle hex_replay_open(const char* path_utf8);
HEX_GLOVE_API void hex_replay_close(HexReplayHandle replay);
HEX_GLOVE_API int hex_replay_get_info(HexReplayHandle replay, HexRecordingInfo* info);

HEX_GLOVE_API int hex_replay_read_frame(HexReplayHandle replay, uint64_t index, HexRecordingFrame* frame);

/** Seek clamps to duration, selecting latest frame at/before time. */
HEX_GLOVE_API int hex_replay_seek_time(HexReplayHandle replay, double position_ms);
HEX_GLOVE_API int hex_replay_play(HexReplayHandle replay, int loop);
HEX_GLOVE_API int hex_replay_pause(HexReplayHandle replay);
HEX_GLOVE_API int hex_replay_set_speed(HexReplayHandle replay, double speed); /**< 0.05 .. 16 */
HEX_GLOVE_API int hex_replay_get_state(HexReplayHandle replay, HexReplayState* state);
/** Caller advances wall time [0,3600] seconds; stored frame is held (no interpolation). */
HEX_GLOVE_API int hex_replay_tick(HexReplayHandle replay, double elapsed_seconds, HexRecordingFrame* frame);
/** CSV uses Unity palm_local header/columns; requires FK for every valid hand. */
HEX_GLOVE_API int hex_replay_export_csv(HexReplayHandle replay, const char* path_utf8);

enum { HEX_BROADCAST_UNITY_QUATERNION_JSON = 1,
    HEX_BROADCAST_UNITY_POSITION_JSON = 2,
    HEX_BROADCAST_UNITY_POSE_JSON = 3,
    HEX_BROADCAST_SDK_ANGLES_JSON = 4,
    HEX_BROADCAST_UNITY_PRESSURE_JSON = 5,
    HEX_BROADCAST_UNITY_PRECISE_ANGLES_JSON = 6 };
typedef struct HexBroadcastConfig {
    uint32_t struct_size;
    uint32_t format;
    char target_ipv4[64]; /**< Numeric IPv4; default caller choice should be 127.0.0.1. */
    uint32_t port;
    double max_fps; /**< [1,300]; enforced by the SDK monotonic clock. */
    uint32_t allow_broadcast; /**< Explicitly enable SO_BROADCAST for broadcast targets. */
} HexBroadcastConfig;
typedef struct HexBroadcastInfo {
    uint32_t struct_size;
    uint32_t running;
    uint64_t packets_sent;
    uint64_t bytes_sent;
    uint64_t rate_limited;
    uint64_t failures;
} HexBroadcastInfo;
/** Pure encode; no network. Return byte count including NUL, failure=0. */
HEX_GLOVE_API uint32_t hex_broadcast_encode(const HexRecordingFrame* frame, uint32_t format, char* output, uint32_t capacity);
/* Explicit transport metadata for externally scheduled UDP senders. */
HEX_GLOVE_API uint32_t hex_broadcast_encode_ex(const HexRecordingFrame* frame, uint32_t format, uint64_t packet_sequence, uint32_t target_fps, char* output, uint32_t capacity);

/** Original Unity pitch/side/roll/two_pitch/end_pitch schema; nullable hands emit
 * zero arrays. Explicit UTC is required; snapshots retain SDK monotonic time. */
HEX_GLOVE_API uint32_t hex_broadcast_encode_angles(const HexAnglesSnapshot* left,const HexAnglesSnapshot* right,uint64_t frame_index,int64_t utc_ms,char* output,uint32_t capacity);

HEX_GLOVE_API uint32_t hex_recording_get_last_error(char* output, uint32_t capacity);

#ifdef __cplusplus
}
#endif
