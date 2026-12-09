#pragma once
#include "hex_glove/hex_mocap_api.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Optional final-pose articulation. Preserves the existing calibrated fingertip
 * positions while redistributing thumb motion and adding bounded ulnar cupping.
 * This is a kinematic prior, not an additional position measurement. It runs
 * after contact/filter/collision, never feeds calibration or source history,
 * and bypasses capture, untracked data, diagnostic baseline and non-M11 rigs.
 * Revision 2026110401 couples root axial motion to the thumb bending plane
 * and adds bounded ring/little middle/distal opposition. Intermediate joints
 * may move; calibrated tips, individual bone lengths and collision policy are
 * retained. This motion is a bounded pose prior, not measured joint anatomy.
 * Revision 2026110402 doubles the 0401 thumb opposition request (additional
 * root roll cap 56 degrees), subject to the same tip/absolute-limit/collision
 * checks. Ring/little opposition also gains a continuous approach cue and
 * larger bounded plane motion. Existing source/calibration data are unchanged.
 * Revision 2026110403 uses one neutral-hand-derived anatomical polarity for
 * both inward/outward thumb opposition, preserving the 0402 magnitude outside
 * a smooth one-degree neutral band. Root swing and fingertip guards remain.
 * Revision 2026110404 adds bounded root/middle/distal plane coupling during
 * independent ring/little curl, even without thumb proximity. Common four-
 * finger curl suppresses this added component; existing contact guards remain.
 * Revision 2026110405 carries thumb root opposition into both following world
 * frames without attenuating it by the root-to-tip-axis projection. Straight
 * distal chains retain axial frame motion; endpoint and joint guards remain.
 * Revision 2026110406 replaces the stacked thumb geometry/plane enhancements
 * with a root-guided, flex-separated constrained middle-segment solve. The
 * pre-articulation MCP position, root shaft, bone lengths and tip stay fixed;
 * the enhancement cannot increase the input MCP geometric bend or transfer
 * distal flex into it. Source/calibration features remain compatible.
 * Revision 2026110407 replaces the direction-only thumb pole target with the
 * closest endpoint-chord rotation to the added root rotation. Root and both
 * following segments share a feasible drive scale; conflicting axial signs
 * reduce the whole enhancement rather than counter-rotating the children.
 * A small bounded MCP geometric bend increase permits same-direction motion;
 * the original IP local relation, root shaft, MCP pivot, lengths and tips are
 * retained. This supersedes 0406's zero-increase MCP policy. No source,
 * calibration, filtering or managed ABI changes are required.
 * Revision 2026110408 bounds thumb axial motion at inward opposition and
 * allows ring/little intermediate joint centers to redistribute so that both
 * middle and distal shafts can turn toward the thumb/palm together. Calibrated
 * tips, personal segment lengths and joint/collision guards remain protected.
 * Independent-curl/contact activation is retained; common fist closure does
 * not enable the independent-curl component.
 * The inward thumb settling center is transient per-hand state. Profile loads,
 * tracking resets, capture and relevant policy changes clear it; it is never
 * serialized into personal geometry or calibration data.
 * Revision 2026110501 increases only the little-finger three-link proximal
 * swing budget from 6 to 8 degrees, allowing a stronger inward middle/distal
 * turn while retaining all endpoint, direction, hinge and collision guards.
 * Session-only policy: importing a profile preserves it. Existing clients start
 * disabled; config_init supplies conservative settings with enabled=1.
 */
typedef struct HexMocapArticulationConfig {
    uint32_t struct_size,version,enabled,thumb_enabled,ulnar_enabled;
    float thumb_strength,ulnar_strength;
    float endpoint_tolerance_m; /* numerical acceptance tolerance, [1e-6, 5e-5] */
} HexMocapArticulationConfig;

enum HexMocapArticulationFlags {
    HEX_ARTICULATION_CAPTURE_BYPASS=1,
    HEX_ARTICULATION_UNSUPPORTED=2,
    HEX_ARTICULATION_GUARDED=4
};
/* active/rejected bits: 1 thumb, 2 ring, 4 little. Rejected includes no feasible
 * improvement, not invalid tracking. A guarded pose remains a valid old pose.
 */
typedef struct HexMocapArticulationState {
    uint32_t struct_size,version,active_mask,rejected_mask,flags;
    float max_tip_error_m;
    /* Total final orientation changes, including axial opposition roll. */
    float thumb_root_change_deg,thumb_middle_change_deg,thumb_tip_rotation_change_deg;
    float ulnar_root_shift_m[2],ulnar_root_swing_deg[2];
    /* Thumb from 0406: accepted root-drive scale. Child-pole limiting is
     * reported by HEX_ARTICULATION_GUARDED; it does not imply zero root motion. */
    float accepted_strength[3];
} HexMocapArticulationState;

/* Observational comparison of the cached pose immediately before articulation
 * and the published pose of the same frame. No solve, capture or history update.
 * valid_mask: 1 thumb bending plane, 2 ring directions, 4 little directions.
 * Orientation deltas are geometrically separated from joint displacement.
 */
typedef struct HexMocapArticulationGeometryState {
    uint32_t struct_size,version,valid_mask,frame_sequence;
    int64_t timestamp_ms;
    float thumb_ip_shift_m,thumb_plane_change_deg;
    float thumb_root_swing_deg,thumb_root_axial_change_deg;
    float ulnar_dip_shift_m[2],ulnar_middle_swing_deg[2],ulnar_distal_swing_deg[2];
} HexMocapArticulationGeometryState;

HEX_GLOVE_API int hex_mocap_articulation_config_init(HexMocapArticulationConfig* config);
HEX_GLOVE_API int hex_mocap_set_articulation_config(HexMocapHandle handle,int hand,const HexMocapArticulationConfig* config);
HEX_GLOVE_API int hex_mocap_get_articulation_config(HexMocapHandle handle,int hand,HexMocapArticulationConfig* config);

#ifdef __cplusplus
}
#endif
