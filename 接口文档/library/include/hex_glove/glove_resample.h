#pragma once

#include "hex_glove/types.h"
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Four physical receive streams, in the same order as receive diagnostics.
 * Wire addresses are 0x20, 0x2A, 0x10, 0x1A respectively. */
enum {
    HEX_RESAMPLE_LEFT_ROOT = 0,
    HEX_RESAMPLE_LEFT_TIP = 1,
    HEX_RESAMPLE_RIGHT_ROOT = 2,
    HEX_RESAMPLE_RIGHT_TIP = 3,
    HEX_RESAMPLE_STREAM_COUNT = 4
};

typedef struct HexGloveResampleConfig {
    uint32_t struct_size, version;
    uint32_t enabled;
    uint32_t output_hz;             /* 1..1000; default 120. */
    uint32_t delay_us;              /* Default 50000; target trails host time. */
    uint32_t max_gap_us;            /* Default 80000; largest interpolation bracket. */
    uint32_t max_age_us;            /* Default 100000; newest bracket endpoint age at publication. */
    uint32_t history_capacity;      /* Per stream, 2..4096; default 256. */
    uint32_t queue_capacity;        /* Output queue, 1..4096; default 256. */
} HexGloveResampleConfig;

typedef struct HexGloveResampledStream {
    int64_t before_timestamp_us;    /* Actual monotonic host receive times; 0 if absent. */
    int64_t after_timestamp_us;
    uint64_t source_epoch;          /* Receive continuity epoch, never bridges an outage. */
    uint32_t before_sequence;       /* 01/18: wire sequence. 02/34: low byte of stream frame count. */
    uint32_t after_sequence;
    uint32_t quaternion_valid_mask; /* Bits 0..5; missing sensor slots stay zero. */
    uint32_t reserved;
    HexQuat rotations[6];
} HexGloveResampledStream;

typedef struct HexGloveResampledFrame {
    uint32_t struct_size, version;
    uint64_t output_sequence;       /* Monotonic synthetic output ID, not a hardware ID. */
    uint64_t timeline_epoch;        /* Changes on configuration/reconnect/clock reset. */
    int64_t target_timestamp_us;    /* Shared by all four streams, exact integer grid. */
    int64_t publication_timestamp_us;
    uint32_t valid_mask;            /* Stream bits; zero means no usable bracket/data. */
    uint32_t interpolated_mask;     /* Subset of valid_mask; endpoints differ in time. */
    HexGloveResampledStream streams[HEX_RESAMPLE_STREAM_COUNT];
} HexGloveResampledFrame;

typedef struct HexGloveResampleStats {
    uint32_t struct_size, version;
    uint64_t generated_frames;
    uint64_t valid_frames[HEX_RESAMPLE_STREAM_COUNT];
    uint64_t interpolated_frames[HEX_RESAMPLE_STREAM_COUNT];
    uint64_t invalid_frames[HEX_RESAMPLE_STREAM_COUNT];
    uint64_t queue_dropped_frames;
    uint64_t skipped_grid_frames;   /* Bounded catch-up after a long pump/consumer pause. */
    uint64_t timeline_resets;
    uint64_t stream_history_resets[HEX_RESAMPLE_STREAM_COUNT];
    uint64_t output_sequence;
    uint64_t timeline_epoch;
    int64_t last_target_timestamp_us;
    uint32_t queued_frames;
    uint32_t history_sizes[HEX_RESAMPLE_STREAM_COUNT];
    uint32_t reserved;
} HexGloveResampleStats;

/* This is delayed resampling of host reception times, not hardware clock sync.
 * SLERP uses normalized shortest-path quaternions. There is no extrapolation,
 * repeated-last-sample fill, or promise of a new physical measurement per output.
 * Missing/invalid quaternion slots are zero and never replaced with identity.
 * A stream is valid when at least one slot has valid endpoint quaternions; users
 * must also inspect quaternion_valid_mask for the sensor slots they require.
 * Both hands may have different validity even though their target time is equal. */

#ifdef __cplusplus
}
#endif
