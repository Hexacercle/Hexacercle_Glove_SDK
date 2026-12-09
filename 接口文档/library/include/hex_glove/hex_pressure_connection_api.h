#pragma once
#include "hex_glove/hex_pressure_api.h"
#ifdef __cplusplus
extern "C" {
#endif
typedef struct HexPressureConnection* HexPressureConnectionHandle;
typedef struct HexPressureConnectionConfig {
    uint32_t struct_size,version;
    int32_t hand; /* -1 any, 0 left, 1 right */
    char windows_port[128],linux_port[256];
    int32_t auto_detect,detect_timeout_ms,probe_timeout_ms,baud_rate,read_timeout_ms;
    int32_t auto_reconnect,reconnect_delay_ms,maximum_reconnect_delay_ms,frame_timeout_ms,open_on_start;
} HexPressureConnectionConfig;
enum HexPressureConnectionState { HEX_PRESSURE_DISCONNECTED=0,HEX_PRESSURE_DISCOVERING=1,
    HEX_PRESSURE_PROBING=2,HEX_PRESSURE_CONNECTED=3,HEX_PRESSURE_RECONNECTING=4,HEX_PRESSURE_FAULTED=5 };
typedef struct HexPressureConnectionStatus {
    uint32_t struct_size;
    int32_t state,reconnect_attempt,last_error; /* 1 open,2 discovery timeout,3 read/stream timeout */
    uint64_t next_retry_ms,last_frame_ms;
    char active_port[256];
} HexPressureConnectionStatus;
/* Optional custom transport. Read is nonblocking: 0 no data, -1 failure.
 * No callbacks run in a background thread. All API calls use one owner thread.
 * Set while stopped; context and functions must outlive the connection handle.
 */
typedef struct HexPressureTransport {
    uint32_t struct_size;
    void* context;
    int (*open)(void* context,const char* port,int baud_rate);
    int (*read)(void* context,uint8_t* bytes,uint32_t capacity);
    void (*close)(void* context);
} HexPressureTransport;
HEX_GLOVE_API int hex_pressure_connection_config_init(HexPressureConnectionConfig* config,int hand);
/* Borrows an idle pressure handle until destroy; do not open/feed that handle
 * concurrently. Calibrations/tare stay in the pressure handle across reconnect.
 */
HEX_GLOVE_API HexPressureConnectionHandle hex_pressure_connection_create(HexPressureHandle pressure);
HEX_GLOVE_API void hex_pressure_connection_destroy(HexPressureConnectionHandle handle);

HEX_GLOVE_API int hex_pressure_connection_start(HexPressureConnectionHandle handle,const HexPressureConnectionConfig* config,uint64_t monotonic_ms);

/* Poll nonblocking state machine; max 4096 bytes + one candidate open per call.
 * Time must be nondecreasing. Returns accepted frame count, -1 invalid arguments.
 * Port/stream faults are reported by get_status, allowing configured retries.
 */
HEX_GLOVE_API int hex_pressure_connection_update(HexPressureConnectionHandle handle,uint64_t monotonic_ms);
HEX_GLOVE_API int hex_pressure_connection_get_status(HexPressureConnectionHandle handle,HexPressureConnectionStatus* status);

#ifdef __cplusplus
}
#endif
