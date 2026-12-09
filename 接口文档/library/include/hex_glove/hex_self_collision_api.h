#pragma once
#include "hex_glove/hex_mocap_api.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Geometry queries and joint-space projection only: no rigidbody, impulses,
 * gravity, attraction or changes to positions/scales. All lengths are metres.
 * Joint order: thumb MCP/IP chain, index, middle, ring, little, 3 joints each.
 * Session-only configuration, deliberately not baked into calibration profiles.
 * Default disabled for existing SDK clients; hosts explicitly enable it.
 * Config version 1 retains joint-space contact response and its motion budget.
 * Version 2 projects only a moving finger's penetrating contact component;
 * tangential/independent motion tracks without moving the other finger. It
 * adaptively sweeps raw-to-raw motion, without applying the legacy max_substeps
 * budget as a free-motion rate limiter, or pulling through a surface to satisfy
 * max_correction_deg. A hard safety ceiling still reports SWEEP_LIMIT.
 */
typedef struct HexMocapSelfCollisionConfig {
    uint32_t struct_size,version,enabled,iterations,max_substeps;
    uint32_t finger_pairs,palm_pairs,same_finger_pairs;
    float tolerance_m,max_correction_deg,max_step_deg,sweep_step_deg;
    float root_side_limit_deg,palm_radius_m,palm_width_scale;
    float radius_m[15];
    HexMocapVec3 flex_axis[15]; /* local hinge axes; normalized by the solver */
    float mobility[15];       /* 0 locks a joint; larger values accept more correction */
} HexMocapSelfCollisionConfig;

enum HexMocapSelfCollisionFlags {
    HEX_SELF_COLLISION_ACTIVE=1, HEX_SELF_COLLISION_CORRECTED=2,
    HEX_SELF_COLLISION_UNRESOLVED=4, HEX_SELF_COLLISION_SWEEP_LIMIT=8,
    HEX_SELF_COLLISION_CAPTURE_BYPASS=16, HEX_SELF_COLLISION_MOTION_RESPONSE=32,
    HEX_SELF_COLLISION_RESTING=64, HEX_SELF_COLLISION_HISTORY_REPAIRED=128
};
typedef struct HexMocapSelfCollisionState {
    uint32_t struct_size,version,flags,contacts_before,contacts_after;
    uint32_t iterations_used,substeps_used,corrected_joint_mask;
    float penetration_before_m,penetration_after_m,max_correction_deg;
} HexMocapSelfCollisionState;

/* 0..14 finger capsules, 15..17 palm capsules. Distal caps end at the tip,
 * rather than extending a full radius past the calibrated fingertip.
 */
typedef struct HexMocapSelfCollisionCapsule {
    HexMocapVec3 a,b;
    float radius_m;
    int32_t finger,segment; /* palm finger=-1 */
} HexMocapSelfCollisionCapsule;

/* Authored bone-local geometry in metres, before personal length deformation.
 * Each section's triangle indices are relative to its vertex_offset. */
typedef struct HexMocapCollisionMeshSection {
    uint32_t slot, vertex_offset, vertex_count, index_offset, index_count;
    HexMocapVec3 axis;
    float authored_length_m;
} HexMocapCollisionMeshSection;

/* Initialize to zero, set struct_size and version=1. Static contact sleeps
 * after 0.20 s within a 1-degree target band; the whole touching group wakes
 * beyond 1.5 degrees or on separation. Free motion has no added dead zone. */
typedef struct HexMocapSelfCollisionRestState {
    uint32_t struct_size,version,sleeping_finger_mask;
    float quiet_seconds[5];
    HexQuat target_anchor[15],output_anchor[15];
} HexMocapSelfCollisionRestState;

/* Opt-in contact-only hinge bounds, independent of the existing config ABI.
 * Angles are signed twists about config.flex_axis relative to neutral locals.
 * A measured target outside the interval is preserved; contact correction may
 * move it towards the interval but cannot drive it farther outside. Use hinge
 * joints (PIP/DIP), not multi-axis thumb or MCP joints, in joint_mask.
 */
typedef struct HexMocapSelfCollisionJointLimits {
    uint32_t struct_size,version,enabled,joint_mask;
    HexQuat neutral_local_rotation[15];
    float flex_min_deg[15],flex_max_deg[15];
} HexMocapSelfCollisionJointLimits;

HEX_GLOVE_API int hex_mocap_set_self_collision_config(HexMocapHandle handle,int hand,const HexMocapSelfCollisionConfig* config);
HEX_GLOVE_API int hex_mocap_get_self_collision_config(HexMocapHandle handle,int hand,HexMocapSelfCollisionConfig* config);

#ifdef __cplusplus
}
#endif
