#pragma once
#include "hex_glove/hex_mocap_api.h"

#ifdef __cplusplus
extern "C" {
#endif

enum {
    HEX_MOCAP_CALIBRATION_POLICY_LEARNED = 0,
    HEX_MOCAP_CALIBRATION_POLICY_STABLE_REFERENCE = 1
};

/* Version 1, 12 bytes, per hand. Default mode=0 preserves learned playback.
 * Mode 1 uses the R/mounting sensor driver and fixed target geometry without
 * pose-dependent calibration compensation, personalized/online wrist bias,
 * contact replay/assistance, legacy offsets, four-step replay or CCD fallback.
 * Basic articulation/opposition, display filtering, collision and anatomical
 * retargeting remain separately configured. This does not remove sensor drift.
 * During explicit calibration/capture the acquisition algorithm runs normally;
 * configured mode 1 resumes automatically when acquisition finishes.
 *
 * Session policy only: profiles do not store it. Loads, R and transactional
 * calibration preserve it. A newly created session starts in mode 0. Changing
 * mode resets transient histories, never R, geometry, observations or fits.
 * Init/get require the exact struct_size. Set also requires version=1 and a
 * valid mode. Changing mode during acquisition returns 0; setting the current
 * mode is an idempotent success. Invalid requests make no changes.
 */
typedef struct HexMocapCalibrationPolicy {
    uint32_t struct_size,version,mode;
} HexMocapCalibrationPolicy;

HEX_GLOVE_API int hex_mocap_set_calibration_policy(HexMocapHandle handle,int hand,const HexMocapCalibrationPolicy* policy);
HEX_GLOVE_API int hex_mocap_get_calibration_policy(HexMocapHandle handle,int hand,HexMocapCalibrationPolicy* policy);

#ifdef __cplusplus
}
#endif
