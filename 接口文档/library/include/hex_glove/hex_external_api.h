#pragma once
#include "hex_glove/hex_mocap_api.h"

#ifdef __cplusplus
extern "C" {
#endif

#define HEX_EXTERNAL_API_VERSION 0x00010000u
#define HEX_EXTERNAL_ANGLE_COUNT 15u

/* Angle slots, in degrees, use one JointAngleHub definition for both hands. */
enum HexExternalAngleIndex {
    HEX_EXTERNAL_THUMB_CMC = 0, HEX_EXTERNAL_THUMB_MCP = 1, HEX_EXTERNAL_THUMB_IP = 2,
    HEX_EXTERNAL_INDEX_MCP = 3, HEX_EXTERNAL_INDEX_PIP = 4, HEX_EXTERNAL_INDEX_DIP = 5,
    HEX_EXTERNAL_MIDDLE_MCP = 6, HEX_EXTERNAL_MIDDLE_PIP = 7, HEX_EXTERNAL_MIDDLE_DIP = 8,
    HEX_EXTERNAL_RING_MCP = 9, HEX_EXTERNAL_RING_PIP = 10, HEX_EXTERNAL_RING_DIP = 11,
    HEX_EXTERNAL_LITTLE_MCP = 12, HEX_EXTERNAL_LITTLE_PIP = 13, HEX_EXTERNAL_LITTLE_DIP = 14
};

enum HexExternalErrorCode {
    HEX_EXTERNAL_OK = 0,
    HEX_EXTERNAL_INVALID_ARGUMENT = 1,
    HEX_EXTERNAL_BAD_STRUCT_SIZE = 2,
    HEX_EXTERNAL_PORT_OPEN_FAILED = 3,
    HEX_EXTERNAL_PROFILE_LOAD_FAILED = 4,
    HEX_EXTERNAL_UPDATE_FAILED = 5,
    HEX_EXTERNAL_NO_CAPTURED_FRAME = 6,
    HEX_EXTERNAL_NO_TRACKED_HAND = 7,
    HEX_EXTERNAL_ANGLE_CALIBRATION_FAILED = 8,
    HEX_EXTERNAL_NO_FRESH_FRAME = 9
};

typedef struct HexExternalFrame {
    uint32_t struct_size;
    uint32_t version;
    uint64_t update_index;       /* One successful capture call; not a device sequence. */
    int64_t host_timestamp_ms;   /* Monotonic host time of capture, not Unix UTC. */
    uint32_t mocap_status;
    uint32_t tracked_hand_mask;  /* 1 left, 2 right: at least one tracked joint. */
    uint32_t fresh_hand_mask;    /* 1 left, 2 right: new device frame in latest update. */
    uint32_t angle_valid_mask;   /* 1 left, 2 right: all 15 angle fields valid. */
    HexMocapDisplayPose pose[2]; /* Each hand retains its own SDK timestamp/sequence. */
    float flexion_deg[2][HEX_EXTERNAL_ANGLE_COUNT];
} HexExternalFrame;

typedef struct HexExternalErrorInfo {
    uint32_t struct_size;
    uint32_t code;               /* HexExternalErrorCode */
    char message_utf8[128];
} HexExternalErrorInfo;

typedef struct HexExternalSession* HexExternalHandle;

#ifdef __cplusplus
}
#endif
