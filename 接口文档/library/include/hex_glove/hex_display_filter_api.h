#pragma once
#include "hex_glove/hex_mocap_api.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Optional output-pose smoothing, independent of sensor micro-jitter filtering.
 * Smooths all 21 local rotations, including the palm, after contact solving and
 * before final self-collision. Local positions/scales are unchanged; world
 * transforms are rebuilt from filtered rotations. Sensor/source measurements
 * are not smoothed by this stage. Capture, calibration and diagnostic-baseline
 * views bypass it. While enabled, legacy live tip-distance gates use the
 * pre-filter/pre-collision tips, avoiding feedback of output smoothing delay.
 *
 * Version 1, 28 bytes. Native default: disabled, .14 s, .018 s, 8 degrees,
 * 90 degrees/s. All floats must be finite. still_tau_s=.001..1,
 * fast_tau_s=.001..still_tau_s, response_angle_deg=1..45,
 * motion_speed_deg_s=1..2000. No angle dead zone is introduced.
 *
 * Session policy only: not serialized in profiles. Profile loads and session
 * transactions preserve the configuration, while tracking/model/calibration
 * resets discard output history. Switching enabled resets only output history;
 * parameter-only changes retain it. Getters never advance any filtering.
 */
typedef struct HexMocapDisplayFilterConfig {
    uint32_t struct_size,version,enabled;
    float still_tau_s,fast_tau_s,response_angle_deg,motion_speed_deg_s;
} HexMocapDisplayFilterConfig;

HEX_GLOVE_API int hex_mocap_set_display_filter_config(HexMocapHandle handle,const HexMocapDisplayFilterConfig* config);
HEX_GLOVE_API int hex_mocap_get_display_filter_config(HexMocapHandle handle,HexMocapDisplayFilterConfig* config);

#ifdef __cplusplus
}
#endif
