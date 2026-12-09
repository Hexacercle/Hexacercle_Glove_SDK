#pragma once
#include "hex_glove/hex_glove_api.h"
#ifdef __cplusplus
extern "C" {
#endif
typedef struct HexPressureSession* HexPressureHandle;
typedef struct HexHillCalibration {
    float saturation_adc, half_saturation_force_n, exponent, maximum_input_adc_sum, maximum_force_n;
} HexHillCalibration;
typedef struct HexPressureCalibration {
    uint32_t struct_size, version; /* version 2: Unity Hill schema */
    HexHillCalibration fingers[5];
} HexPressureCalibration;
typedef struct HexPressureSnapshot {
    uint32_t struct_size, version;
    int32_t hand, valid, tare_applied, connected; /* SDK hand 0 left, 1 right */
    uint64_t sequence, timestamp_ms, tare_revision;
    uint8_t raw_adc[256];
    int32_t finger_adc_sum[5];
    float finger_force_n[5], point_force_n[60];
    int64_t point_force_tenths[60];
} HexPressureSnapshot;
/* All return 1 on success / 0 on invalid input, unless explicitly stated.
 * Handle operations are serialized internally. Do not destroy concurrently.
 * Serial framing: AA 55 03 99 01 (01 left / 02 right), then 256 ADC bytes.
 * Public API hand is always 0 left / 1 right; transport side conversion is SDK owned.
 */
HEX_GLOVE_API HexPressureHandle hex_pressure_create(void);
HEX_GLOVE_API void hex_pressure_destroy(HexPressureHandle handle);

/* Snapshot returns latest calculation; 0 if no frame. Caller supplies struct_size.
 * Tare/config changes immediately recalculate latest output without new sequence.
 */
HEX_GLOVE_API int hex_pressure_get_snapshot(HexPressureHandle handle, int hand, HexPressureSnapshot* snapshot);

#ifdef __cplusplus
}
#endif
