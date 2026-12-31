#pragma once

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct HexQuat {
    float x;
    float y;
    float z;
    float w;
} HexQuat;

typedef enum HexGloveImuLayout {
    HEX_GLOVE_LAYOUT_UNKNOWN = 0,
    HEX_GLOVE_LAYOUT_SEVEN = 7,
    HEX_GLOVE_LAYOUT_ELEVEN = 11
} HexGloveImuLayout;

/** High nibble of Adjust byte 17, independent of the M7/M11 sensor layout. */
typedef enum HexGloveModel {
    HEX_GLOVE_MODEL_UNKNOWN = -1,
    HEX_GLOVE_MODEL_STANDARD = 0,
    HEX_GLOVE_MODEL_PRO_Q = 1,
    HEX_GLOVE_MODEL_PRO_F = 2,
    HEX_GLOVE_MODEL_PRO_S = 3,
    /** Legacy names for the same wire codes. Use layout to identify M11. */
    HEX_GLOVE_MODEL_M11_PRO_Q = HEX_GLOVE_MODEL_PRO_Q,
    HEX_GLOVE_MODEL_M11_PRO_F = HEX_GLOVE_MODEL_PRO_F
} HexGloveModel;

/** Product line after combining the model code with the IMU layout. */
typedef enum HexGloveProductLine {
    HEX_GLOVE_PRODUCT_UNKNOWN = 0,
    HEX_GLOVE_PRODUCT_M11_PRO_Q = 1,
    HEX_GLOVE_PRODUCT_M11_PRO_F = 2,
    HEX_GLOVE_PRODUCT_M11_PRO_S = 3,
    HEX_GLOVE_PRODUCT_M7_PRO_Q = 4,
    HEX_GLOVE_PRODUCT_M7_PRO_F = 5,
    HEX_GLOVE_PRODUCT_M7_PRO_S = 6,
    HEX_GLOVE_PRODUCT_M7 = 7,
    HEX_GLOVE_PRODUCT_M11 = 11
} HexGloveProductLine;

enum { HEX_GLOVE_HW_CHECK_BYTES = 18 };

/**
 * One-shot device meta for Unity UI / environment check.
 * hw_check_* bytes: [0]=firmware major,[1]=firmware minor,[2]=hardware major,
 * [3]=hardware minor,[4..5]=device code ASCII.
 * [17] is the original packed model/size byte. Short reports are zero-padded.
 * Use hex_glove_get_hardware_info to distinguish missing data from standard S.
 */
typedef struct HexGloveDeviceSnapshot {
    int32_t left_enabled;
    int32_t right_enabled;
    int32_t left_new_node;
    int32_t right_new_node;
    int32_t layout_left;    /**< HexGloveImuLayout */
    int32_t layout_right;
    int32_t product_left;   /**< HexGloveProductLine */
    int32_t product_right;
    int32_t route;
    int32_t route_received;
    double batt_left;
    double batt_right;
    uint8_t hw_check_left[HEX_GLOVE_HW_CHECK_BYTES];
    uint8_t hw_check_right[HEX_GLOVE_HW_CHECK_BYTES];
    int32_t hw_check_left_valid;
    int32_t hw_check_right_valid;
} HexGloveDeviceSnapshot;

typedef struct HexSyncedGloveFrame {
    uint8_t frame_sequence;
    uint8_t left_sequence;
    uint8_t right_sequence;
    int32_t left_filled;
    int32_t right_filled;
    int64_t timestamp_ms;
    HexQuat left_fingers[6];
    HexQuat right_fingers[6];
} HexSyncedGloveFrame;

typedef struct HexSyncedGloveStats {
    int64_t total_synced_frames;
    int64_t left_filled_frames;
    int64_t right_filled_frames;
} HexSyncedGloveStats;

/** Root and NewNode copied under ONE decoder lock. Receive times are monotonic
 * host times of quaternion packets, not battery/metadata packet timestamps.
 * This is a latest-packet snapshot, not a hardware-synchronized pair.
 */
typedef struct HexGloveRawHandFrame {
    uint32_t struct_size;
    int32_t root_live;
    int32_t tip_live;
    int32_t layout;
    int64_t root_timestamp_ms;
    int64_t tip_timestamp_ms;
    /* For 02/34, these are the low eight bits of each stream's receive count.
     * Check host timestamps as well. Zero is valid after a wrap. */
    uint32_t root_sequence;
    uint32_t tip_sequence;
    HexQuat root[6];
    HexQuat tip[6];
} HexGloveRawHandFrame;

/* Cumulative since session creation. Node order: left root, left tip,
 * right root, right tip. Checksum mismatches are observed, not newly rejected. */
typedef struct HexGloveReceiveDiagnostics {
    uint32_t struct_size, version;
    uint64_t bytes, frames, checksum_mismatches, framing_errors;
    uint64_t rotations[4];
} HexGloveReceiveDiagnostics;

#ifdef __cplusplus
}
#endif
