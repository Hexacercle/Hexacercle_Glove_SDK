#pragma once
#include "hex_glove/hex_glove_api.h"
#include "hex_glove/mocap_contact.h"
#include "hex_glove/mocap_calib_types.h"
#include "hex_glove/hex_fourstep_api.h"

#ifdef __cplusplus
extern "C" {
#endif

/* All functions return 1 on success, 0 on rejected input unless documented.
 * Caller owns all buffers. On failure outputs and persistent state are unchanged. */
typedef struct HexMocapJointAffine { uint32_t valid; float scale, bias; } HexMocapJointAffine;
typedef struct HexMocapJointAffineSet { uint32_t struct_size; HexMocapJointAffine joint[3]; uint32_t used_samples; } HexMocapJointAffineSet;

typedef struct HexMocapUnityScaleConfig {
    uint32_t struct_size, version;
    int32_t thumb_mode; /* 0 RawStep0, 1 CapToLongFingerMean, 2 BlendHighOutliers */
    int32_t palm_mode; /* 0 five-finger mean, 1 middle only, 2 skip */
    float thumb_max_ratio, thumb_blend, clamp_min, clamp_max;
    uint32_t thumb_gradient_enabled, apply_lengths, apply_step3_tweak;
    float thumb_gradient[4], step3_tweak[4];
    uint32_t preserve_scale_mask; /* canonical display slots; preserve current node scale */
} HexMocapUnityScaleConfig;

typedef struct HexMocapCcdConfig {
    uint32_t struct_size, version;
    uint32_t segment_assist, finger_assist;
    float fade_seconds, bend_start_deg, bend_full_deg;
    uint32_t euler_additive_mask; /* else deltaQuaternion * baseQuaternion */
    uint32_t fist_suppression, fist_min_fingers;
    float fist_zone_m, fist_ambiguity_m, fist_exit_extra_m;
} HexMocapCcdConfig;
typedef struct HexMocapCcdFrame {
    uint32_t struct_size;
    float dt_seconds, mcp_deg[4], dip_deg[4];
    uint32_t calibrated_finger_mask;
    int32_t replay_active; /* any trajectory runtime exists: skip legacy finger assist */
    int32_t replay_finger; /* -1 or index..little 0..3 */
    float replay_weight;
    HexMocapVec3 calibrated_mcp_extra[4];
    HexMocapVec3 base_offset[21];
} HexMocapCcdFrame;
typedef struct HexMocapCcdState {
    uint32_t struct_size;
    int32_t active_finger, segment_finger;
    float visual_weight, runtime_weight, segment_weight, glove_gap_m;
    HexMocapVec3 applied_offset[21];
} HexMocapCcdState;
typedef struct HexMocapCcdSession* HexMocapCcdHandle;

typedef struct HexMocapPivotSample { HexMocapVec3 pivot, thumb_tip, opposing_tip; HexQuat parent_world; float weight; } HexMocapPivotSample;

typedef struct HexMocapUnityJson* HexMocapUnityJsonHandle;
typedef struct HexMocapUnityJsonInfo { uint32_t struct_size, schema_kind, schema_version, hand_mask; char user_id[128]; uint32_t trajectory_count[2][4]; uint32_t node_offset_count; } HexMocapUnityJsonInfo;
typedef struct HexMocapUnityWearRom {
    uint32_t struct_size, mcp_valid, dip_valid, thumb_valid, yaw_valid, habit_ready;
    float mcp_rest[4],mcp_peak[4],mcp_dir[4],dip_rest[4],dip_peak[4],dip_dir[4];
    float thumb_root_full,thumb_tip_full,yaw_abduct,yaw_adduct,bend_open,bend_closed;
    int32_t preferred_style[4], glove_size_index, is_seven_sensor;
} HexMocapUnityWearRom;
typedef struct HexMocapUnityNodeOffset { char node_name[128], pair_key[64]; uint32_t kind; HexMocapVec3 euler; } HexMocapUnityNodeOffset;
typedef struct HexMocapUnityGestureSettings {
    uint32_t struct_size;
    float mcp_min,mcp_max,dip_min,dip_max,habit_write_blend,habit_prefer_bias;
    float runtime_thumb_strength,runtime_finger_strength,natural_feel_strength,snap_max_strength,snap_gap_blend;
    uint32_t pip_coeff_valid[2][4]; float pip_a[2][4],pip_b[2][4];
} HexMocapUnityGestureSettings;

#ifdef __cplusplus
}
#endif

