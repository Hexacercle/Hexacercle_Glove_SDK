#pragma once

#include "hex_glove/types.h"
#include "hex_glove/glove_resample.h"
#include "hex_glove/glove_imu_pair.h"
#include "hex_glove/index_imu_frame.h"

#include <stdint.h>

#if defined(_WIN32)
#  define HEX_GLOVE_API __declspec(dllimport)
#else
#  define HEX_GLOVE_API
#endif

#ifdef __cplusplus
extern "C" {
#endif

typedef struct HexGloveSession* HexGloveHandle;

HEX_GLOVE_API int hex_glove_get_raw_hand_frame(HexGloveHandle handle, int hand, HexGloveRawHandFrame* out_frame);
HEX_GLOVE_API int hex_glove_get_receive_diagnostics(HexGloveHandle handle, HexGloveReceiveDiagnostics* out);

HEX_GLOVE_API HexGloveHandle hex_glove_create(void);
HEX_GLOVE_API void hex_glove_destroy(HexGloveHandle handle);

/* Live port bits after a wired start: left=1, right=2. Zero in receiver mode. */
HEX_GLOVE_API uint32_t hex_glove_get_wired_open_mask(HexGloveHandle handle);

/* Callbacks for an already open and configured 921600-baud port. The SDK
 * copies this structure and borrows the context until abort/destroy returns.
 * On start failure it releases the context before returning. The caller owns
 * the port and closes it after abort. Lifecycle operations must be serialized.
 * read returns 0 for no data, -1 on I/O failure, or the count up to capacity.
 * write returns 1 after writing all bytes. flush_input returns 1 on success.
 * Callbacks are serialized by the SDK, may run on its receive thread, must
 * finish promptly, and must not call back into the SDK with this handle. */
typedef struct HexGloveExternalIo {
    uint32_t struct_size;
    void* context;
    int (*read)(void* context, uint8_t* buffer, uint32_t capacity);
    int (*write)(void* context, const uint8_t* bytes, uint32_t length);
    int (*flush_input)(void* context);
} HexGloveExternalIo;

HEX_GLOVE_API void hex_glove_send_get_route(HexGloveHandle handle);

/** Fill device meta snapshot (layout/product/route/battery/hwcheck). Returns 1 on success. */
HEX_GLOVE_API int hex_glove_get_device_snapshot(HexGloveHandle handle, HexGloveDeviceSnapshot* out);

#ifdef __cplusplus
}
#endif
