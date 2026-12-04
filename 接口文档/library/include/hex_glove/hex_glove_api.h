#pragma once

#include "hex_glove/types.h"
#include "hex_glove/glove_resample.h"
#include "hex_glove/glove_imu_pair.h"
#include "hex_glove/index_imu_frame.h"

#include <stdint.h>

#if defined(_WIN32) || defined(_WIN64)
#  ifdef HEX_GLOVE_EXPORTS
#    define HEX_GLOVE_API __declspec(dllexport)
#  else
#    define HEX_GLOVE_API __declspec(dllimport)
#  endif
#else
#  if defined(HEX_GLOVE_EXPORTS)
#    define HEX_GLOVE_API __attribute__((visibility("default")))
#  else
#    define HEX_GLOVE_API
#  endif
#endif

#ifdef __cplusplus
extern "C" {
#endif

typedef struct HexGloveSession* HexGloveHandle;

HEX_GLOVE_API int hex_glove_get_raw_hand_frame(HexGloveHandle handle, int hand, HexGloveRawHandFrame* out_frame);
HEX_GLOVE_API int hex_glove_get_receive_diagnostics(HexGloveHandle handle, HexGloveReceiveDiagnostics* out);

/* Non-consuming read of the latest 0x02 packet, independent of quaternion and
 * pair queues. hand: 0=left, 1=right. group: 0=A/root, 1=B/tip.
 * Initialize out->struct_size. Returns 1 for a packet up to 500 ms old, even
 * if individual slots have valid=0. Returns 0 if missing/stale or on error. */
HEX_GLOVE_API int hex_glove_get_latest_acceleration(HexGloveHandle handle, int hand, int group, HexGloveAccelerationSnapshot* out);

/* Dequeue one validated physical group pair or one assembled index-finger frame.
 * Initialize out->struct_size. Returns 0 when empty or on invalid arguments.
 * Both queues are bounded, independent, and cleared on disconnect. */
HEX_GLOVE_API int hex_glove_try_dequeue_imu_pair(HexGloveHandle handle, HexGloveImuPair* out);
HEX_GLOVE_API int hex_glove_try_dequeue_index_imu_frame(HexGloveHandle handle, int hand, HexGloveIndexImuFrame* out);

/* Existing handles default to resampling disabled. init returns the enabled
 * 120 Hz/50 ms defaults; set explicitly opts in and resets buffered history.
 * Output structures require struct_size. Repeated latest reads retain the same
 * output_sequence until a new grid target is published. Dequeue removes one
 * queued target. Return 0 means no output yet/invalid arguments, not a valid
 * all-zero frame. A returned frame can have valid_mask=0 during input loss.
 * Stats accumulate across resets; raw receive counters remain physical input. */
HEX_GLOVE_API int hex_glove_resample_config_init(HexGloveResampleConfig* config);
HEX_GLOVE_API int hex_glove_set_resample_config(HexGloveHandle handle, const HexGloveResampleConfig* config);
HEX_GLOVE_API int hex_glove_get_resample_config(HexGloveHandle handle, HexGloveResampleConfig* config);
HEX_GLOVE_API int hex_glove_get_latest_resampled_frame(HexGloveHandle handle, HexGloveResampledFrame* out);
HEX_GLOVE_API int hex_glove_try_dequeue_resampled_frame(HexGloveHandle handle, HexGloveResampledFrame* out);
HEX_GLOVE_API int hex_glove_get_resample_stats(HexGloveHandle handle, HexGloveResampleStats* out);
/* Clear raw resampling history/output while retaining config and cumulative stats. */
HEX_GLOVE_API int hex_glove_reset_resample(HexGloveHandle handle);

HEX_GLOVE_API HexGloveHandle hex_glove_create(void);
HEX_GLOVE_API void hex_glove_destroy(HexGloveHandle handle);

HEX_GLOVE_API int hex_glove_start(HexGloveHandle handle, const char* port_name);
/* Open distinct wired serial ports in left/right order. Each port must emit
 * its assigned hand's packets. Both ports are released if setup fails.
 * Serialize start, abort and destroy calls for this handle. */
HEX_GLOVE_API int hex_glove_start_wired(HexGloveHandle handle, const char* left_port, const char* right_port);
/* Live port bits after a wired start: left=1, right=2. Zero in receiver mode. */
HEX_GLOVE_API uint32_t hex_glove_get_wired_open_mask(HexGloveHandle handle);
/* Last wired setup failure, using the same stage and platform code as
 * hex_glove_get_last_open_error. hand: 0=left, 1=right, -1=no single port. */
HEX_GLOVE_API int hex_glove_get_last_wired_open_error(HexGloveHandle handle, int* hand,
                                                     uint32_t* stage, uint32_t* platform_code);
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
HEX_GLOVE_API int hex_glove_start_external(HexGloveHandle handle, const HexGloveExternalIo* io);
/* Wired pair of independently opened callback transports, left then right.
 * Both obey HexGloveExternalIo's lifetime rules. Each port's callbacks are
 * serialized, but callbacks for different ports may execute concurrently. */
HEX_GLOVE_API int hex_glove_start_wired_external(HexGloveHandle handle,
                                                const HexGloveExternalIo* left_io,
                                                const HexGloveExternalIo* right_io);
/* Last start failure on this handle. stage: 0=none, 1=invalid port or callbacks,
 * 2=OS open, 3=serial configuration, 4=receiver handshake, 5=receive thread.
 * platform_code is GetLastError on Windows or errno on Linux; 0 if unavailable. */
HEX_GLOVE_API int hex_glove_get_last_open_error(HexGloveHandle handle,
                                                uint32_t* stage, uint32_t* platform_code);
HEX_GLOVE_API void hex_glove_shutdown(HexGloveHandle handle);
HEX_GLOVE_API void hex_glove_abort(HexGloveHandle handle);

HEX_GLOVE_API void hex_glove_send_get_route(HexGloveHandle handle);
/* Route describes a shared receiver and is unavailable for a wired pair. */
HEX_GLOVE_API int hex_glove_is_route_received(HexGloveHandle handle);
HEX_GLOVE_API int hex_glove_get_route(HexGloveHandle handle);

HEX_GLOVE_API int hex_glove_is_left_enabled(HexGloveHandle handle);
HEX_GLOVE_API int hex_glove_is_right_enabled(HexGloveHandle handle);
HEX_GLOVE_API int hex_glove_is_left_new_node_enabled(HexGloveHandle handle);
HEX_GLOVE_API int hex_glove_is_right_new_node_enabled(HexGloveHandle handle);

/** Write 6 quaternions into out_quats[6]. Returns 1 on success. */
HEX_GLOVE_API int hex_glove_get_waist_left(HexGloveHandle handle, HexQuat* out_quats);
HEX_GLOVE_API int hex_glove_get_waist_right(HexGloveHandle handle, HexQuat* out_quats);

/** Optional hardware check bytes (18). Pass NULL to skip. */
HEX_GLOVE_API int hex_glove_get_waist_left_ex(HexGloveHandle handle, HexQuat* out_quats, uint8_t* hardware_check18);
HEX_GLOVE_API int hex_glove_get_waist_right_ex(HexGloveHandle handle, HexQuat* out_quats, uint8_t* hardware_check18);

/** pitch[5], yaw[5] relative to palm (finger 0). */
HEX_GLOVE_API int hex_glove_get_glove_left(HexGloveHandle handle, double* out_pitch5, double* out_yaw5);
HEX_GLOVE_API int hex_glove_get_glove_right(HexGloveHandle handle, double* out_pitch5, double* out_yaw5);

HEX_GLOVE_API int hex_glove_get_new_node_left(HexGloveHandle handle, double* out_pitch5, double* out_yaw5);
HEX_GLOVE_API int hex_glove_get_new_node_right(HexGloveHandle handle, double* out_pitch5, double* out_yaw5);

HEX_GLOVE_API int hex_glove_get_new_node_quat_left(HexGloveHandle handle, HexQuat* out_quats);
HEX_GLOVE_API int hex_glove_get_new_node_quat_right(HexGloveHandle handle, HexQuat* out_quats);

HEX_GLOVE_API double hex_glove_get_batt_left(HexGloveHandle handle);
HEX_GLOVE_API double hex_glove_get_batt_right(HexGloveHandle handle);

HEX_GLOVE_API HexGloveImuLayout hex_glove_get_imu_layout_left(HexGloveHandle handle);
HEX_GLOVE_API HexGloveImuLayout hex_glove_get_imu_layout_right(HexGloveHandle handle);

/** Copy HardwareCheck 18 bytes. hand: 0=left 1=right. Returns 1 if data present. */
HEX_GLOVE_API int hex_glove_get_hardware_check(HexGloveHandle handle, int hand, uint8_t out18[HEX_GLOVE_HW_CHECK_BYTES]);

/** Fill device meta snapshot (layout/product/route/battery/hwcheck). Returns 1 on success. */
HEX_GLOVE_API int hex_glove_get_device_snapshot(HexGloveHandle handle, HexGloveDeviceSnapshot* out);

HEX_GLOVE_API uint8_t hex_glove_get_frame_seq_left(HexGloveHandle handle);
HEX_GLOVE_API uint8_t hex_glove_get_frame_seq_right(HexGloveHandle handle);

/* Legacy receiver-paired queue. Wired ports have independent frame numbers.
 * Use per-hand timestamps or the optional host-clock resampler in wired mode. */
HEX_GLOVE_API int hex_glove_try_dequeue_synced(HexGloveHandle handle, HexSyncedGloveFrame* out_frame);
HEX_GLOVE_API HexSyncedGloveStats hex_glove_get_synced_stats(HexGloveHandle handle);

/** Debug: total raw serial bytes received since start. */
HEX_GLOVE_API uint64_t hex_glove_get_rx_bytes(HexGloveHandle handle);

/**
 * Thumb Unity alignment. current_quat is Unity thumb pose; original_quat receives raw sensor.
 * Returns aligned Unity quaternion.
 */
HEX_GLOVE_API HexQuat hex_glove_get_thumb_left(HexGloveHandle handle, HexQuat current_quat, HexQuat* original_quat);
HEX_GLOVE_API HexQuat hex_glove_get_thumb_right(HexGloveHandle handle, HexQuat current_quat, HexQuat* original_quat);

#ifdef __cplusplus
}
#endif
