#pragma once
#include "hex_glove/hex_glove_api.h"
#include "hex_glove/mocap_model.h"
#ifdef __cplusplus
extern "C" {
#endif

/* Final-display geometry angles, independent of the sensor-driver diagnostic angles.
 * Slots and units are HexMocapDisplayPose (21 slots, metres, degrees). A handle
 * contains two independent hands. APIs return 1 on success, 0 on invalid input.
 * Caller supplies struct_size for every output/config; failures are atomic.
 * Configure/calibrate/update on one thread; use separate handles across threads. */
typedef struct HexAnglesOpaque* HexAnglesHandle;
typedef struct HexAnglesConfig {
    uint32_t struct_size, version;
    HexMocapVec3 palmRightAxisLocal, palmNormalAxisLocal;
    int32_t invertLeftThumbSpreadSign, invertRightThumbSpreadSign;
    int32_t invertLeftThumbFlexionSign, invertRightThumbFlexionSign;
    int32_t holdFourFingerMcpOnLargeFrameJump;
    float fourFingerMcpLargeFrameJumpThresholdDeg, littleFingerMcpJumpThresholdDeg, fourFingerMcpSignFlipHoldMaxAbsDeg;
    int32_t enableWristAdaptiveFingerSmoothing;
    float wristSpeedFollowDegPerSec, wristSpeedStrongDegPerSec, fingerSmoothTauFollowSec, fingerSmoothTauStrongSec;
    float fingerRelativeDeadzoneDeg, spreadRelativeDeadzoneDeg, wristFrozenSignalBlendThreshold;
    int32_t enableWristHardHold, hardHoldFlexionOnWrist, hardHoldSpreadOnWrist, hardHoldLittleMcpWithSpread;
    float spreadHoldEnterDegPerSec, spreadHoldExitDegPerSec, flexionHoldEnterDegPerSec, flexionHoldExitDegPerSec;
    float wristHoldReleaseLagSec, intentionalSpreadBreakDeg, intentionalFlexBreakDeg;
    int32_t enableThumbSpreadWristHold;
    float thumbSpreadHoldEnterDegPerSec, thumbSpreadHoldExitDegPerSec, thumbSpreadHoldReleaseLagSec;
    float intentionalThumbSpreadBreakDeg, thumbSpreadRelativeDeadzoneDeg, thumbSpreadTauOnWristSec, thumbSpreadIntentionalCatchUpAlpha;
    int32_t enableDualConditionWristHold;
    float fingerStillMaxRelSpeedDegPerSec;
    int32_t dualConditionHoldFlexionWhenFingerStill, dualConditionGateSpreadHold, enableStaticFingerHold;
    float staticHoldEnterMaxRelSpeedDegPerSec, staticHoldExitMinRelSpeedDegPerSec, dualConditionFlexionEnterDegPerSec;
    int32_t enableWristMotionFreezeAllFingers, wristMotionFreezeFlexion, wristMotionFreezeSpread;
    float wristMotionFreezeEnterDegPerSec, wristMotionFreezeExitDegPerSec, wristMotionFreezeReleaseLagSec;
    int32_t wristMotionFreezeBlockIntentionalBreak;
    float flexionIntentionalCatchUpAlpha;
    int32_t preferFingerFollowability, holdThumbPipOnLargeFrameJump;
    float thumbPipLargeFrameJumpThresholdDeg;
    int32_t holdThumbDipUiOnBriefBackDirection, thumbDipUiBackDirectionHoldFrames;
    float thumbDipUiBackDirectionNoiseThresholdDeg, rightThumbPipGain, rightThumbDipGain;
    float fourFingerFlexionUiNegativeDisplayFloorDeg;
    /* Unity samples data-view geometry at 30 Hz; zero disables the interval.
     * postCalibrateRealignSec is retained for old config/profile roundtrips.
     * The explicit calibration neutral remains fixed until recalibration. */
    float sampleIntervalSec, postCalibrateRealignSec;
    int32_t thumbMapPersonalized[2];
    float thumbMapMinDeg[2], thumbMapMaxDeg[2], thumbMapFallbackDeg[2];
    float thumbMapAlpha[2], thumbMapDeadzoneFraction[2];
} HexAnglesConfig;

typedef struct HexAnglesNeutral {
    uint32_t struct_size, version, valid_mask;
    float base[5][4]; /* thumb,index,middle,ring,little x MCP,PIP,DIP,spread */
    HexMocapVec3 flex_axis[5], thumb_projected_direction, thumb_plane_normal;
    HexQuat palm_local_rotation;
    float thumb_twist;
    uint32_t thumb_plane_valid;
} HexAnglesNeutral;

typedef struct HexAnglesSnapshot {
    uint32_t struct_size, version, valid_mask, calibrated;
    int64_t timestamp_ms;
    uint32_t frame_sequence, flags; /* 1 wrist frozen; bit 2 reserved (legacy realignment) */
    float finger[5][4]; /* actual cached values used by Unity hardware/UDP */
    float ui_finger[5][4]; /* four-finger negative floor; thumb PIP/DIP >=0 */
    HexMocapVec3 palm_twist_degrees;
    float thumb_twist_degrees, thumb_plane_degrees, thumb_hardware_smoothed_degrees;
    int32_t thumb_hardware_255;
    float thumb_flexion_readout_degrees; /* MCP + PIP * .5, as current Unity */
    float thumb_to_tip_mm[4], wrist_speed_deg_sec, wrist_smooth_blend;
    float finger_speed_deg_sec[5];
    uint32_t flex_hold_mask, spread_hold_mask, static_hold_mask, thumb_plane_valid;
} HexAnglesSnapshot;

HEX_GLOVE_API int hex_angles_config_init(HexAnglesConfig* config);
HEX_GLOVE_API HexAnglesHandle hex_angles_create(void);
HEX_GLOVE_API HexAnglesHandle hex_angles_clone(HexAnglesHandle handle);
HEX_GLOVE_API void hex_angles_destroy(HexAnglesHandle handle);
/* set_config resets all baselines and filters; callers recalibrate explicitly. */
HEX_GLOVE_API int hex_angles_set_config(HexAnglesHandle handle, const HexAnglesConfig* config);
HEX_GLOVE_API int hex_angles_get_config(HexAnglesHandle handle, HexAnglesConfig* config);
HEX_GLOVE_API int hex_angles_reset(HexAnglesHandle handle, uint32_t hand_mask);
HEX_GLOVE_API int hex_angles_calibrate(HexAnglesHandle handle, int hand, const HexMocapDisplayPose* pose);
/* Optional wrist world rotation matches Unity rig.wrist; NULL uses palm. force
 * bypasses sample interval but does not allow time to go backwards. */
HEX_GLOVE_API int hex_angles_update(HexAnglesHandle handle, int hand, const HexMocapDisplayPose* pose, const HexQuat* wrist_world, int force);
HEX_GLOVE_API int hex_angles_get_snapshot(HexAnglesHandle handle, int hand, HexAnglesSnapshot* output);
HEX_GLOVE_API int hex_angles_get_neutral(HexAnglesHandle handle, int hand, HexAnglesNeutral* output);
HEX_GLOVE_API int hex_angles_set_neutral(HexAnglesHandle handle, int hand, const HexAnglesNeutral* neutral);
HEX_GLOVE_API int hex_angles_thumb_ui_readout(const HexAnglesSnapshot* snapshot, int row, float mcp_deadzone_deg, float* degrees);
HEX_GLOVE_API int hex_angles_closest_pinch(const HexAnglesSnapshot* snapshot, float threshold_mm, int* finger, float* distance_mm);
/* Versioned named JSON fields; size query via output=NULL/capacity=0.
 * needed includes NUL. Decode requires all fields and applies atomically. */
HEX_GLOVE_API int hex_angles_config_to_json(const HexAnglesConfig* config,char* output,uint32_t capacity,uint32_t* needed);
HEX_GLOVE_API int hex_angles_config_from_json(const char* json,uint32_t size,HexAnglesConfig* config);
HEX_GLOVE_API int hex_angles_neutral_to_json(const HexAnglesNeutral* neutral,char* output,uint32_t capacity,uint32_t* needed);
HEX_GLOVE_API int hex_angles_neutral_from_json(const char* json,uint32_t size,HexAnglesNeutral* neutral);

/* JointAngleHub geometry, separate from PreciseHandAngleCalculator: callers can
 * define any of the canonical 21 joints, customize axes/ROM, and choose the
 * three original spread geometries. Values retain Unity's world-space thumb
 * neutral-outgoing comparison; choose Precise angles for palm-relative UI. */
enum HexAngleJointType { HEX_ANGLE_NONE=0, HEX_ANGLE_WRIST=1, HEX_ANGLE_THUMB_CMC=2,
    HEX_ANGLE_THUMB_MCP=3, HEX_ANGLE_THUMB_IP=4, HEX_ANGLE_MCP=5,
    HEX_ANGLE_PIP=6, HEX_ANGLE_DIP=7, HEX_ANGLE_TIP=8 };
typedef struct HexAngleJointDefinition {
    int32_t joint_type, enabled, enable_abduction, clamp, default_range;
    HexMocapVec3 flexion_axis, abduction_axis;
    float flexion_min, flexion_max, abduction_min, abduction_max;
} HexAngleJointDefinition;
typedef struct HexAngleHubConfig {
    uint32_t struct_size, version;
    HexAngleJointDefinition joint[21];
    HexMocapVec3 mcp_plane_normal_local, spread_bone_direction_local, spread_palm_normal_local;
    int32_t mcp_absolute, sequential_twist, smooth_output;
    float smooth_speed;
    int32_t spread_mode; /* 0 signed projected middle,1 adjacent3D,2 palm->tip */
    int32_t spread_axis_mode; /* 0 bone local direction,1 anchor->tip */
    int32_t spread_normal_source; /* 0 palm local normal,1 cross(index,middle) */
    int32_t spread_anchor_offset; /* 0,1,2 in each finger chain */
} HexAngleHubConfig;
typedef struct HexAngleHubState {
    uint32_t struct_size, version, calibrated, valid_mask;
    HexQuat neutral_rotation[21];
    HexMocapVec3 neutral_outgoing_world[21], neutral_outgoing_palm[21];
    float neutral_flexion[21], flexion[21], abduction[21], abduction_geometric[21];
    float spread[5], thumb_elevation, thumb_vs_index, thumb_nail_to_palm;
    uint32_t spread_valid, thumb_aux_valid;
} HexAngleHubState;
HEX_GLOVE_API int hex_angle_hub_config_init(HexAngleHubConfig* config);
HEX_GLOVE_API int hex_angle_hub_state_init(HexAngleHubState* state);
HEX_GLOVE_API int hex_angle_hub_calibrate(const HexAngleHubConfig* config, HexAngleHubState* state, const HexMocapDisplayPose* pose, const HexMocapVec3* camera_forward);
HEX_GLOVE_API int hex_angle_hub_update(const HexAngleHubConfig* config, HexAngleHubState* state, const HexMocapDisplayPose* pose, float dt_seconds, const HexMocapVec3* camera_forward, const HexMocapVec3* nail_world_normal);
HEX_GLOVE_API int hex_angle_joint_range(int joint_type, float* flexion_min, float* flexion_max, float* abduction_min, float* abduction_max);
HEX_GLOVE_API int hex_angle_hub_sum_flexion(const HexAngleHubConfig* config, const HexAngleHubState* state, int finger, float* degrees);
#ifdef __cplusplus
}
#endif
