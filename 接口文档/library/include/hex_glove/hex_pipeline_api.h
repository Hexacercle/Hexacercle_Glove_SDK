#pragma once
#include "hex_glove/hex_mocap_api.h"
#include "hex_glove/hex_model_driver_api.h"
#include "hex_glove/hex_angles_api.h"
#include "hex_glove/hex_fourstep_api.h"
#include "hex_glove/hex_runtime_offsets_api.h"
#ifdef __cplusplus
extern "C" {
#endif
typedef struct HexMocapPipelineConfig {
    uint32_t struct_size,version;
    int32_t model_driver_enabled,ccd_enabled,fourstep_enabled;
    HexModelDriverConfig model_driver;
    HexMocapCcdConfig ccd;
    HexFourStepDriveConfig fourstep;
} HexMocapPipelineConfig;
enum HexMocapPipelineStage {
    HEX_PIPELINE_MODEL_DRIVER=1, HEX_PIPELINE_FOURSTEP=2, HEX_PIPELINE_CCD=4,
    HEX_PIPELINE_PRECISE_ANGLES=8, HEX_PIPELINE_RUNTIME_OFFSETS=16,
    HEX_PIPELINE_CONTACT_REPLAY=32, HEX_PIPELINE_SELF_COLLISION=64,
    HEX_PIPELINE_DISPLAY_FILTER=128, HEX_PIPELINE_ARTICULATION=256
};
typedef struct HexMocapPipelineState {
    uint32_t struct_size,version,ready,applied_mask,failed_mask;
    int64_t timestamp_ms;
    uint32_t frame_sequence;
} HexMocapPipelineState;

/* Recorder source and display target may be different models. Set the target
 * with set_skeleton_definition, then the source here. This derives source bind
 * and PIP neutrals and invalidates R. No source keeps the legacy one-model path. */
HEX_GLOVE_API int hex_mocap_set_source_skeleton_definition(HexMocapHandle handle,int hand,const HexMocapSkeletonDefinition* definition);
HEX_GLOVE_API int hex_mocap_get_source_skeleton_definition(HexMocapHandle handle,int hand,HexMocapSkeletonDefinition* definition);
HEX_GLOVE_API int hex_mocap_set_pipeline_config(HexMocapHandle handle,int hand,const HexMocapPipelineConfig* config);
HEX_GLOVE_API int hex_mocap_get_pipeline_config(HexMocapHandle handle,int hand,HexMocapPipelineConfig* config);
/* ready=0 after model/configuration changes, until a successful input update.
 * failed_mask identifies a rejected stage; never treat it as verified final data. */
HEX_GLOVE_API int hex_mocap_get_pipeline_state(HexMocapHandle handle,int hand,HexMocapPipelineState* state);

/* get_display_pose now contains final SDK model mapping/CCD when enabled;
 * get_driver_display_pose exposes the pre-mapping FK for diagnostic comparison.
 * Reading either API is pure: repeating a getter never advances smoothing.
 */
HEX_GLOVE_API int hex_mocap_get_driver_display_pose(HexMocapHandle handle,int hand,HexMocapDisplayPose* pose);
HEX_GLOVE_API int hex_mocap_get_precise_angles(HexMocapHandle handle,int hand,HexAnglesSnapshot* angles);
/* Current per-hand control and model-limit reference. */
HEX_GLOVE_API int hex_mocap_get_angle_neutral(HexMocapHandle handle,int hand,HexAnglesNeutral* neutral);

/* Display-only angles relative to the selected flat of this hand's last guarded R.
 * Returns 0 until a display reference is available. Use get_precise_angles for control. */
HEX_GLOVE_API int hex_mocap_get_readout_angles(HexMocapHandle handle,int hand,HexAnglesSnapshot* angles);

HEX_GLOVE_API int hex_mocap_calibrate_angles(HexMocapHandle handle,int hand_mask);

HEX_GLOVE_API int hex_mocap_load_unity_json(HexMocapHandle handle,const char* utf8_path);
#ifdef __cplusplus
}
#endif
