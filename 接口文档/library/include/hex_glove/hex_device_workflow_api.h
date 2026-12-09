#pragma once
#include "hex_glove/hex_runtime_api.h"
#ifdef __cplusplus
extern "C" {
#endif
typedef struct HexHardwareCalibrationState {
    uint32_t struct_size,version,required_readings,consecutive_readings,completed;
    uint32_t fingerprint_size;
    uint8_t fingerprint[24];
} HexHardwareCalibrationState;
HEX_GLOVE_API int hex_hardware_calibration_init(HexHardwareCalibrationState* state,uint32_t required_readings);
/* Call at the host's chosen status-read cadence (Unity defaults to one second).
 * Identical cached reads count, matching Unity. This is not a count of fresh
 * device packets. Completion latches until init; no calibration command is sent.
 * infos[0]=left, infos[1]=right; valid=0 means no readable hardware-check data. */
HEX_GLOVE_API int hex_hardware_calibration_update(HexHardwareCalibrationState* state,const HexGloveHardwareInfo* infos2,uint32_t connected_mask);

typedef struct HexGloveTopologyState {
    uint32_t struct_size,version,seven_streak,eleven_streak,locked_eleven,resolved_seven;
    float mcp_deviation_deg,pip_deviation_deg;
} HexGloveTopologyState;

typedef struct HexReceiverConnectionOpaque* HexReceiverConnectionHandle;
enum HexReceiverConnectionPhase { HEX_RECEIVER_STOPPED=0,HEX_RECEIVER_SEARCHING=1,
    HEX_RECEIVER_PROBING=2,HEX_RECEIVER_CONNECTED=3,HEX_RECEIVER_RETRY=4,HEX_RECEIVER_FAILED=5 };
typedef struct HexReceiverConnectionConfig {
    uint32_t struct_size,version;
    int32_t auto_detect,auto_reconnect,probe_ms,reconnect_ms;
    char preferred_port[256];
} HexReceiverConnectionConfig;
typedef struct HexReceiverConnectionState {
    uint32_t struct_size,version,phase,connected_hand_mask,attempts,failures;
    int64_t timestamp_ms,next_action_ms;
    char port[256];
} HexReceiverConnectionState;
/* Optional transport is for alternative adapters and reproducible tests.
 * open returns write/open success; poll returns 1 if receiver port remains
 * usable, 0 if disconnected; hand_mask is live glove data. */
typedef struct HexReceiverTransport {
    uint32_t struct_size;
    void* context;
    int (*open)(void* context,const char* port);
    int (*poll)(void* context,uint32_t* hand_mask);
    void (*close)(void* context);
} HexReceiverTransport;

/* Receiver lifetime, independent of whether left/right glove is powered on. */
HEX_GLOVE_API int hex_glove_is_receiver_open(HexGloveHandle glove);
#ifdef __cplusplus
}
#endif
