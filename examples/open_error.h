#pragma once
#include "hex_glove/hex_glove_api.h"
#include <cstdio>

// Read this before retrying an open on the same glove handle.
inline void print_open_error(HexGloveHandle glove, const char* port) {
    uint32_t stage = 0, platform_code = 0;
    if (hex_glove_get_last_open_error(glove, &stage, &platform_code))
        std::fprintf(stderr, "port=%s port_error_stage=%u platform_error_code=%u\n",
                     port, stage, platform_code);
    else
        std::fprintf(stderr, "hex_glove_get_last_open_error returned 0 (port=%s)\n", port);
}
