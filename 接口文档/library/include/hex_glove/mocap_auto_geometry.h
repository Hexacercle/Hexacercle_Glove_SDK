#pragma once
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif
/** Guided fingertip-contact geometry stage, between seven-step base poses and
 * contact replay calibration. This estimates a bounded model around a fixed
 * preset; it does not measure anatomical lengths or detect physical contact.
 * Finger=0..3 index/middle/ring/little, pose_index=0..3. Samples target 10 per
 * independently held pose, fresh frames only. Bits in completed_pose_mask are
 * finger*4+pose. Error values are inferred MODEL contact RMS in metres.
 */
typedef struct HexMocapAutoGeometryState {
    uint32_t struct_size,version;
    uint32_t state; /* 0 inactive, 1 awaiting explicit contact label, 2 collecting,
                     * 3 finished (accepted_mask may be zero), 4 skipped. */
    uint32_t configured_mask,hand_mask,finger,pose_index;
    uint32_t samples[2],completed_pose_mask[2],accepted_mask,reason[2];
    float baseline_error_m[2],fitted_error_m[2],progress;
} HexMocapAutoGeometryState;
/* Fit reasons: 0 accepted; 1 invalid; 2 missing poses; 3 insufficient variation;
 * 4 unstable; 5 already aligned; 6 no improvement; 7 held-out poses worsened;
 * 8 hit adjustment bounds; 9 numerical failure. Session reasons: 100 repeated
 * pose; 101 missing/fresh M11 input; 102 user skipped; 103 transaction rejected;
 * 104 contact replay already exists. Unknown errors are -1, not zero accuracy.
 */
#ifdef __cplusplus
}
#endif
