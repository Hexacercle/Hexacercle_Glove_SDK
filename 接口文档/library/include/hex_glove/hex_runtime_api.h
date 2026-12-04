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
/* Legacy sessions retain their defaults until this policy is set.
 * init enables hardware size selection; choosing any size disables the old
 * fixed MCP overlay, matching OnGloveMcpSizeSelected. Re-selecting size or
 * changing effective layout invalidates R and ROM, requiring a new calibration.
 * Forced modes select a solver; lock modes reject known mismatching hardware.
 */
HEX_GLOVE_API int hex_mocap_runtime_policy_init(HexMocapRuntimePolicy* policy);
HEX_GLOVE_API int hex_mocap_set_runtime_policy(HexMocapHandle handle,int hand,const HexMocapRuntimePolicy* policy);
HEX_GLOVE_API int hex_mocap_get_runtime_policy(HexMocapHandle handle,int hand,HexMocapRuntimePolicy* policy);
HEX_GLOVE_API int hex_mocap_select_glove_size(HexMocapHandle handle,int hand_mask,int glove_size);
HEX_GLOVE_API int hex_mocap_get_runtime_state(HexMocapHandle handle,int hand,HexMocapRuntimeState* state);
/* Pure Unity layout lock/fallback policy. Returns effective 7/11, or 0 if a
 * detected layout is unsupported. Unknown Auto uses NewNode recent activity. */
HEX_GLOVE_API int hex_mocap_resolve_layout(int mode,int detected_layout,int new_node_active);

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
HEX_GLOVE_API int hex_glove_sync_config_init(HexGloveSyncConfig* config);
HEX_GLOVE_API int hex_glove_sync_state_init(HexGloveSyncState* state);
/* Consumes the last of <= primary+tail queued frames, following the Unity
 * fill-flag branches and cached-top rules. raw[2] must be sampled AFTER dequeue.
 * Input/output may alias, but state and buffers must be distinct.
 */
HEX_GLOVE_API int hex_glove_sync_select(const HexGloveSyncConfig* config,HexGloveSyncState* state,
    const HexSyncedGloveFrame* frames,uint32_t count,const HexGloveRawHandFrame* raw2,int64_t now_ms,HexGloveRawHandFrame* output2);
HEX_GLOVE_API int hex_mocap_set_sync_config(HexMocapHandle handle,const HexGloveSyncConfig* config);
HEX_GLOVE_API int hex_mocap_get_sync_config(HexMocapHandle handle,HexGloveSyncConfig* config);
HEX_GLOVE_API int hex_mocap_get_sync_state(HexMocapHandle handle,HexGloveSyncState* state);

typedef struct HexGloveHardwareInfo {
    uint32_t struct_size;
    int32_t valid,layout,glove_size,sensor_count,all_sys_mag_ready;
    uint32_t ready_sensor_mask;
    uint8_t hardware_major,hardware_minor,software_major,software_minor;
    char device_code[3];
    uint8_t sensor_sys[11],sensor_gyro[11],sensor_acc[11],sensor_mag[11];
    uint64_t revision;
} HexGloveHardwareInfo;
/* Exact received Adjust length is retained: absent byte 17 is unknown, not S. */
HEX_GLOVE_API int hex_glove_parse_hardware_info(const uint8_t* bytes,uint32_t length,HexGloveHardwareInfo* info);
HEX_GLOVE_API int hex_glove_get_hardware_info(HexGloveHandle handle,int hand,HexGloveHardwareInfo* info);
/* Receiver-level six-digit ASCII ID returned by command A0 FF FF 28 01 05 FF 0A.
 * start() requests it automatically; request_device_id retries if needed.
 * get returns 1 only after a valid reply, writing seven bytes including NUL.
 * This is one receiver ID, not separate left/right glove IDs. */
HEX_GLOVE_API int hex_glove_request_device_id(HexGloveHandle handle);
HEX_GLOVE_API int hex_glove_get_device_id(HexGloveHandle handle,char* output,uint32_t capacity);
/* command 0=start,1=stop,2=power off,3=read config,5=read ID,6=hardware calibration,8=light magnetic.
 * encode copies original Unity command literals; required includes all bytes.
 * send reuses this handle's existing exclusive port; success means write only.
 * No acknowledgement is invented for commands without a readable response.
 */
HEX_GLOVE_API int hex_glove_encode_command(int command,uint8_t* bytes,uint32_t capacity,uint32_t* required);
HEX_GLOVE_API int hex_glove_send_command(HexGloveHandle handle,int command);
/* UTF-8 newline-separated platform ports, NUL included in required; no I/O to devices. */
HEX_GLOVE_API int hex_glove_list_ports(char* buffer,uint32_t capacity,uint32_t* required);
#ifdef __cplusplus
}
#endif
