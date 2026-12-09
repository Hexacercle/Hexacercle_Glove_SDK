#pragma once

#include "hex_glove/types.h"

typedef struct HexGloveImuAcceleration {
    float x, y, z;            /* Sensor-local acceleration including gravity, m/s^2. */
    uint8_t calibration;      /* Firmware ACC_CAL (0..3), or raw invalid status. */
    uint8_t valid;            /* 1 for ACC_CAL 0..3, including all-zero axes. */
    uint8_t reserved[2];
} HexGloveImuAcceleration;

/* Latest intact 0x02 packet for one physical group. */
typedef struct HexGloveAccelerationSnapshot {
    uint32_t struct_size, version, wire_rtua, sequence;
    int64_t receive_us;       /* Monotonic host receive timestamp in microseconds. */
    HexGloveImuAcceleration acceleration[6];
} HexGloveAccelerationSnapshot;

/* One 0x01/0x02 pair for one physical group. Times are monotonic host
 * receive timestamps in microseconds. Neither packet carries a device tick. */
typedef struct HexGloveImuPair {
    uint32_t struct_size, version;
    uint32_t hand;            /* 0 = left, 1 = right */
    uint32_t group;           /* 0 = A/root, 1 = B/tip */
    uint32_t wire_rtua;       /* Full group byte as received, including high bits. */
    uint32_t sequence;        /* Original 8-bit wire sequence */
    int64_t quaternion_receive_us, acceleration_receive_us;
    HexQuat rotations[6];     /* Original SDK slot order; missing slots are zero. */
    HexGloveImuAcceleration acceleration[6];
} HexGloveImuPair;
