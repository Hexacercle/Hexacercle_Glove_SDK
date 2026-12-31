#pragma once
#include "hex_glove/hex_mocap_api.h"
#ifdef __cplusplus
extern "C" {
#endif
/* Unity GloveSensorLayoutMode numeric values, not sensor counts. */
enum HexLayoutMode { HEX_LAYOUT_AUTO=0, HEX_LAYOUT_FORCE_11=1, HEX_LAYOUT_FORCE_7=2,
    HEX_LAYOUT_LOCK_11=3, HEX_LAYOUT_LOCK_7=4 };
typedef struct HexMocapRuntimePolicy {
    uint32_t struct_size, version;
    int32_t layout_mode;
    int32_t glove_size; /* -1 unselected, 0 S, 1 M, 2 L, 3 XL */
    int32_t auto_hardware_size;
    int32_t mcp_overlay; /* -1 legacy config, 0 disabled, 1 legacy fixed overlay, 2 flex-dependent current-preset extra (mcp_extra_deg peaks; no coupling) */
} HexMocapRuntimePolicy;
typedef struct HexMocapRuntimeState {
    uint32_t struct_size;
    int32_t detected_layout, effective_layout, hardware_supported, glove_size;
    int32_t size_from_hardware;
} HexMocapRuntimeState;

HEX_GLOVE_API int hex_mocap_set_runtime_policy(HexMocapHandle handle,int hand,const HexMocapRuntimePolicy* policy);
HEX_GLOVE_API int hex_mocap_get_runtime_policy(HexMocapHandle handle,int hand,HexMocapRuntimePolicy* policy);

typedef struct HexGloveSyncConfig {
    uint32_t struct_size,version;
    int32_t enabled,primary_budget,tail_budget,freshness_ms,pair_gap_ms;
} HexGloveSyncConfig;
/* Plain caller-owned selector state, also usable to compare an offline packet
 * trace with Unity ConsumeSyncedFrames. Never reinterpret it as a file format. */
typedef struct HexGloveSyncState {
    uint32_t struct_size,version;
    uint32_t has_frame,observed_fill,dequeued,budget_exhausted;
    uint64_t total_updates,total_consumed;
    int64_t last_update_ms,last_frame_ms,hand_fresh_ms[2];
    HexGloveRawHandFrame cached[2];
    uint32_t top_snapshot_valid[2];
} HexGloveSyncState;

typedef struct HexGloveHardwareInfo {
    uint32_t struct_size;
    int32_t valid,layout,glove_size,sensor_count,all_sys_mag_ready;
    uint32_t ready_sensor_mask;
    uint8_t hardware_major,hardware_minor,software_major,software_minor;
    char device_code[3];
    uint8_t sensor_sys[11],sensor_gyro[11],sensor_acc[11],sensor_mag[11];
    int8_t glove_model; /* HexGloveModel. Uses the existing padding before revision. */
    uint64_t revision;
} HexGloveHardwareInfo;
/* Adjust[17] = (glove_model << 4) | glove_size (0 S, 1 M, 2 L, 3 XL).
 * Missing or unsupported values are -1 independently. valid covers the version
 * bytes only. Use layout (7 or 11) to distinguish M7 from M11 for all models.
 * Model codes 1, 2 and 3 select Pro Q, Pro F and Pro S respectively. */
HEX_GLOVE_API int hex_glove_get_hardware_info(HexGloveHandle handle,int hand,HexGloveHardwareInfo* info);

/* Reads the cached wireless receiver ID (six digits and NUL).
 * No I/O. A 0 result leaves the output unchanged. */
HEX_GLOVE_API int hex_glove_get_device_id(HexGloveHandle handle,char* output,uint32_t capacity);

/* 1 confirms the write only. Command 5 requests the receiver ID
 * without invalidating the existing cached ID. */
HEX_GLOVE_API int hex_glove_send_command(HexGloveHandle handle,int command);
/* UTF-8 newline-separated platform ports, NUL included in required; no I/O to devices. */
HEX_GLOVE_API int hex_glove_list_ports(char* buffer,uint32_t capacity,uint32_t* required);
#ifdef __cplusplus
}
#endif
