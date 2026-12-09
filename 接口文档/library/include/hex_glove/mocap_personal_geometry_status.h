#pragma once
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/** Personal geometry and calibration evidence for one hand.
 * Finger masks/counts use index, middle, ring, little (bits 0..3).
 * Contact residuals are distances between MODEL fingertips during replay;
 * they are not errors against independently measured human fingertip positions.
 * A completed calibration preserves the supplied geometric scale. It does not
 * imply that orientation-only sensors measured the person's bone lengths.
 */
typedef struct HexMocapPersonalGeometryStatus {
    uint32_t struct_size;
    uint32_t version;
    int32_t enabled;
    int32_t calibration_complete;
    uint32_t contact_samples[4];
    uint32_t observed_finger_mask;
    uint32_t verified_finger_mask;
    uint32_t quality_version;
    uint32_t model_contact_tested_samples;
    float model_contact_worst_m; /* -1 when no replay audit is available. */
    float model_contact_target_m; /* -1 when no replay audit is available. */
} HexMocapPersonalGeometryStatus;

#ifdef __cplusplus
}
#endif
