#pragma once
#include "hex_glove/hex_glove_api.h"
#include "hex_glove/mocap_model.h"
#ifdef __cplusplus
extern "C" {
#endif
typedef struct HexFourStepCalibration {
    uint32_t struct_size,version,steps; /* bits0..3: captured1..4 */
    float zero_pitch[5],zero_yaw[5],spread_yaw[5],bend_pitch[5],thumb_adduct_yaw;
} HexFourStepCalibration;
typedef struct HexFourStepPercent {
    uint32_t struct_size;
    float bend[5],spread[5],thumb_adduct; /* 0..100, -1 unavailable/range<5deg */
} HexFourStepPercent;
typedef struct HexFourStepSnapshots {
    uint32_t struct_size,version,steps;
    HexQuat local_rotation[4][21]; /* straight,spread,fist,thumb combined */
} HexFourStepSnapshots;
typedef struct HexFourStepDriveConfig {
    uint32_t struct_size,version;
    int32_t mode; /* 0 PureTestDriver max(bend,add),1 SkeletonApplier sequential */
    float pip_follow,spread_weight,thumb_abduct_weight,thumb_adduct_weight;
} HexFourStepDriveConfig;

#ifdef __cplusplus
}
#endif
