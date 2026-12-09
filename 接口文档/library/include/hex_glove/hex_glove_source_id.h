#ifndef HEX_GLOVE_SOURCE_ID_H
#define HEX_GLOVE_SOURCE_ID_H

#include "hex_glove/hex_runtime_api.h"

/* Six receiver digits, '-', 'L' or 'R', and the terminating NUL. */
#define HEX_GLOVE_SOURCE_ID_CAPACITY 9u

enum HexGloveSourceIdResult {
    HEX_GLOVE_SOURCE_ID_OK               =  1,
    HEX_GLOVE_SOURCE_ID_NOT_READY        =  0,
    HEX_GLOVE_SOURCE_ID_INVALID_ARGUMENT = -1,
    HEX_GLOVE_SOURCE_ID_BUFFER_TOO_SMALL = -2,
    HEX_GLOVE_SOURCE_ID_WIRED_UNSUPPORTED = -3
};

/* Identify a wireless receiver slot. This ID follows the receiver and hand
 * side. It cannot identify a physical glove after replacement or re-pairing.
 * hand: 0 left, 1 right. Call on the session's owning thread. This reads
 * cached state without serial writes, blocking on a reply, or checking
 * whether the selected hand is online. For live data, check its fresh bit.
 *
 * Test rc == HEX_GLOVE_SOURCE_ID_OK. Failure leaves an empty string when
 * output is writable and capacity > 0. Closed sessions and pending receiver
 * replies return NOT_READY. WIRED_UNSUPPORTED requires a live wired port.
 * This header-only helper uses the existing SDK 12.01 C ABI. */
static inline int hex_glove_get_logical_source_id(HexGloveHandle glove, int hand,
                                                   char* output, uint32_t capacity)
{
    if (output && capacity > 0) output[0] = '\0';
    if (!glove || !output || (hand != 0 && hand != 1))
        return HEX_GLOVE_SOURCE_ID_INVALID_ARGUMENT;
    if (capacity < HEX_GLOVE_SOURCE_ID_CAPACITY)
        return HEX_GLOVE_SOURCE_ID_BUFFER_TOO_SMALL;
    if (hex_glove_get_wired_open_mask(glove) != 0)
        return HEX_GLOVE_SOURCE_ID_WIRED_UNSUPPORTED;
    if (!hex_glove_get_device_id(glove, output, capacity)) {
        output[0] = '\0';
        return HEX_GLOVE_SOURCE_ID_NOT_READY;
    }
    output[6] = '-';
    output[7] = hand == 0 ? 'L' : 'R';
    output[8] = '\0';
    return HEX_GLOVE_SOURCE_ID_OK;
}

#endif /* HEX_GLOVE_SOURCE_ID_H */
