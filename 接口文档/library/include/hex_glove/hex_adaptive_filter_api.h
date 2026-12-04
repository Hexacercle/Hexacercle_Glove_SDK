#pragma once
#include "hex_glove/hex_mocap_api.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Runtime sensor stabilization for both hands in this session. Digit order:
 * thumb, index, middle, ring, little. This configuration is not serialized in
 * calibration profiles. Changes retain current filter state and take effect
 * with subsequent fresh measurements; getters never advance the filter.
 *
 * Time constants are in seconds. still_tau_s: .001..1; fast_tau_s:
 * .001..still_tau_s; wrist_extra_tau_s: 0...25. Motion/wrist speed scales:
 * 1..10000 degrees/s. Other time constants: .001..10 seconds.
 * Every value must be finite. No parameter introduces an angle dead zone.
 */
typedef struct HexMocapAdaptiveFilterConfig {
    uint32_t struct_size,version;
    float still_tau_s[5];
    float fast_tau_s[5];
    float motion_speed_deg_s[5];
    float wrist_extra_tau_s[5];
    float wrist_finger_release_deg_s[5];
    float velocity_tau_s,wrist_speed_deg_s,wrist_rise_s,wrist_release_s;
} HexMocapAdaptiveFilterConfig;

/* Initialize with struct_size=sizeof(HexMocapAdaptiveFilterConfig).
 * Returns 0 without modifying output when the pointer or size is invalid.
 */
HEX_GLOVE_API int hex_mocap_adaptive_filter_config_init(HexMocapAdaptiveFilterConfig* config);
/* Set validates the complete value before changing any session configuration.
 * Get requires struct_size; its incoming version is ignored.
 */
HEX_GLOVE_API int hex_mocap_set_adaptive_filter_config(HexMocapHandle handle,const HexMocapAdaptiveFilterConfig* config);
HEX_GLOVE_API int hex_mocap_get_adaptive_filter_config(HexMocapHandle handle,HexMocapAdaptiveFilterConfig* config);
/* Optional angular-error-adaptive replacement for the live/V2 articulation
 * filter, shared by both hands. Native sessions default to disabled, retaining
 * the existing fine-motion response. Enabling trades additional small-motion
 * delay for stronger jitter rejection; persistent small motions still pass.
 * Outside calibration capture, a large abrupt sample after a quiet interval
 * waits for the next fresh sample from that same sensor component. An isolated
 * excursion cannot open fast bandwidth or contaminate derivative history;
 * sustained motion is admitted on that next sample (one-source-sample delay).
 *
 * version=1; enabled=0 or 1; response_angle_deg=1..45 (default 10): angular
 * error that selects the fast time constant; quiet_multiplier=1..10 (default
 * 1.5): multiplier on the existing still time constant. Larger values of
 * either parameter increase smoothing. The five per-digit still/fast time
 * constants above remain effective. The palm itself is not filtered here.
 * Runtime only, not serialized; setters preserve pose/history/calibration.
 * Explicit alpha=1 bypass and the legacy dt=0 path remain unchanged.
 */
typedef struct HexMocapMicroJitterConfig {
    uint32_t struct_size,version,enabled;
    float response_angle_deg,quiet_multiplier;
} HexMocapMicroJitterConfig;
/* All return 1 on success, 0 on invalid arguments without modifying state or
 * output. Init/get require struct_size=sizeof(HexMocapMicroJitterConfig).
 */
HEX_GLOVE_API int hex_mocap_micro_jitter_config_init(HexMocapMicroJitterConfig* config);
HEX_GLOVE_API int hex_mocap_set_micro_jitter_config(HexMocapHandle handle,const HexMocapMicroJitterConfig* config);
HEX_GLOVE_API int hex_mocap_get_micro_jitter_config(HexMocapHandle handle,HexMocapMicroJitterConfig* config);
/* Automatic shared navigation-heading correction is enabled by default for
 * the current Unity M11 path. Runtime switch for integration/diagnostics;
 * enabled must be 0 or 1. A changed switch clears nuisance estimates only,
 * preserving physical R, calibration and adaptive-filter configuration.
 * The switch is not stored in profiles. Get requires a nonnull output.
 */
HEX_GLOVE_API int hex_mocap_set_online_wrist_correction_enabled(HexMocapHandle handle,int enabled);
HEX_GLOVE_API int hex_mocap_get_online_wrist_correction_enabled(HexMocapHandle handle,int* enabled);
/* Stability implementation revision, independent of the base ABI version. */
HEX_GLOVE_API uint32_t hex_mocap_get_stability_revision(void);

#ifdef __cplusplus
}
#endif
