#pragma once

#include "hex_glove/glove_imu_pair.h"

/** M11 diagnostic frame. Node order is palm, index proximal, index distal.
 * Times are monotonic host receive times. The protocol has no sensor clock.
 * frame_id counts accepted three-node frames within the current connection. */
typedef struct HexGloveIndexImuFrame {
    uint32_t struct_size;
    uint32_t hand;
    uint32_t root_sequence;
    uint32_t tip_sequence;
    uint64_t frame_id;
    int64_t root_quaternion_receive_us;
    int64_t tip_quaternion_receive_us;
    int64_t root_acceleration_receive_us;
    int64_t tip_acceleration_receive_us;
    HexQuat rotations[3];
    HexGloveImuAcceleration acceleration[3];
} HexGloveIndexImuFrame;
