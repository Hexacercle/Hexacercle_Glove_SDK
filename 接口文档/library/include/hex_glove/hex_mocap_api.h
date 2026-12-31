#pragma once

#include "hex_glove/hex_glove_api.h"
#include "hex_glove/mocap_types.h"
#include "hex_glove/mocap_display_types.h"
#include "hex_glove/mocap_calib_types.h"
#include "hex_glove/joint_bind_table.h"
#include "hex_glove/mocap_frame.h"
#include "hex_glove/mocap_abi.h"
#include "hex_glove/mocap_driver.h"
#include "hex_glove/mocap_model.h"
#include "hex_glove/mocap_personal_geometry_status.h"
#include "hex_glove/mocap_auto_geometry.h"
#include "hex_glove/mocap_contact.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct HexMocapSession* HexMocapHandle;

HEX_GLOVE_API int hex_mocap_set_skeleton_definition(HexMocapHandle handle, int hand, const HexMocapSkeletonDefinition* definition);
HEX_GLOVE_API int hex_mocap_get_skeleton_definition(HexMocapHandle handle, int hand, HexMocapSkeletonDefinition* definition);

HEX_GLOVE_API int hex_mocap_set_hand_shape(HexMocapHandle handle, int hand, const HexMocapHandShape* shape);
HEX_GLOVE_API int hex_mocap_get_hand_shape(HexMocapHandle handle, int hand, HexMocapHandShape* shape);

/** Query effective personal geometry; caller sets struct_size. No sensor length measurement.
 * Set is atomic, rejects edits during calibration, and invalidates dependent contact fits
 * on actual changes. Identical requests are no-ops. Lengths 2..200 mm, root axes +/-300 mm.
 * While enabled, change detailed geometry instead of changing the legacy HandShape. */
HEX_GLOVE_API int hex_mocap_get_personal_geometry(HexMocapHandle handle, int hand, HexMocapPersonalGeometry* geometry);

HEX_GLOVE_API int hex_mocap_get_personal_geometry_status(HexMocapHandle handle, int hand, HexMocapPersonalGeometryStatus* status);

HEX_GLOVE_API int hex_mocap_get_auto_geometry_state(HexMocapHandle handle, HexMocapAutoGeometryState* state);

HEX_GLOVE_API int hex_mocap_auto_geometry_skip(HexMocapHandle handle);

HEX_GLOVE_API int hex_mocap_get_display_pose(HexMocapHandle handle, int hand, HexMocapDisplayPose* pose);

// A freely moving thumb may be interpolated between solved tracking samples.
HEX_GLOVE_API int hex_mocap_get_live_render_pose(HexMocapHandle handle, int hand, HexMocapDisplayPose* pose);

HEX_GLOVE_API int hex_mocap_profile_import(HexMocapHandle handle, const void* buffer, uint32_t size);

/** Read-only Q17 calibration point table for a source profile imported into this
 * session or a committed calibration. UTF-8 JSON, including the terminating NUL
 * in required_size. Query with NULL,0. Returns 0 for non-Q17/no captured
 * endpoints, invalid input, or a short buffer. The table distinguishes retained
 * observations from the fitted model's interior nodes. This local derivative
 * cannot be passed to profile_import. */
HEX_GLOVE_API int hex_mocap_profile_points_json(HexMocapHandle handle, char* output, uint32_t capacity, uint32_t* required_size);
/** Save writes the full HXMPCR01 to path_utf8 and a sibling obtained by replacing
 * its extension with .board.hxb (at most 29,999 bytes including its header).
 * This write limit does not prevent loading valid older, larger board images.
 * Normally pass <name>.hexprofile.
 * UTF-8 paths. Existing files are never overwritten; .hxb paths are reserved for packages.
 * Success means both files are complete. If a valid recording cannot fit into a board
 * package, the new full file is retained without a board and this call returns 0.
 * No separate lossless archive is produced. */
HEX_GLOVE_API int hex_mocap_profile_save(HexMocapHandle handle, const char* path_utf8);

/* Copy committed observations only. NULL/0 queries count; short buffers fail
 * without modifying samples. Reads never advance calibration or filtering. */
HEX_GLOVE_API int hex_mocap_get_contact_trajectory(HexMocapHandle handle,int hand,int finger,HexMocapContactSample* samples,uint32_t capacity,uint32_t* count);

HEX_GLOVE_API int hex_mocap_get_contact_quality(HexMocapHandle handle, int hand, HexMocapContactQuality* quality);

/* Explicitly discard and reacquire both endpoints of the current finger for
 * selected Q17 hands. Allowed only while that contact step is paused (state 4).
 * Keeps other fingers, unselected hands and whole-session cancel rollback.
 * Starts a new bounded preparation/capture attempt; never invoked automatically.
 * Returns 0 without mutation if the request or current input is unavailable. */
HEX_GLOVE_API int hex_mocap_contact_recapture(HexMocapHandle handle, int hand_mask);

HEX_GLOVE_API int hex_mocap_driver_config_init(HexMocapDriverConfig* config, int preset);
HEX_GLOVE_API int hex_mocap_set_driver_config(HexMocapHandle handle, const HexMocapDriverConfig* config);
HEX_GLOVE_API int hex_mocap_get_driver_config(HexMocapHandle handle, HexMocapDriverConfig* config);
HEX_GLOVE_API int hex_mocap_get_hand_driver_state(HexMocapHandle handle, int hand, HexMocapHandDriverState* state);

/** Opt in to retaining R during missing input in this session (default off).
 * Missing input is still invalid. Layout changes and explicit resets clear R. */
HEX_GLOVE_API int hex_mocap_set_preserve_r_on_input_loss(HexMocapHandle handle, int enabled);
/* Opt-in old Unity latest-root/NewNode fallback; strict pairing remains default.
 * Display holds each component at most 750 ms; full silence expires at 500 ms.
 * Calibration requires both components within 250 ms. Tighter configured
 * freshness is honored. Does not persist to calibration files. */
HEX_GLOVE_API int hex_mocap_set_legacy_live_recovery(HexMocapHandle handle, int enabled);
/* Optional M11 original-calibration near-contact assistance (0..1, default 0).
 * Only small thumb rotations are assisted; fingers remain independently driven.
 * Session display policy, retained across profile loads but not saved in profiles.
 * Current Unity client uses 0.25. Capture/verification never applies assistance. */
HEX_GLOVE_API int hex_mocap_set_original_contact_assist(HexMocapHandle handle, int hand, float strength);

/** Session-wide playback switch for both hands (0/1, default 1). Takes effect
 * on the next tracking sample. With both playback options off, endpoint profiles keep their
 * per-digit calibrated drive without target selection, tip closure or wrist
 * contact assistance. Calibration capture and saved profiles are unaffected. */
HEX_GLOVE_API int hex_mocap_set_opposition_assist_enabled(HexMocapHandle handle, int enabled);

/** Flat-hand R after rewearing: rebuild mounting zeros, preserve personal motion/ROM. */
HEX_GLOVE_API int hex_mocap_start_r_capture_remount(HexMocapHandle handle, int hand_mask, float seconds);

/** Stable flat R against a saved gesture profile. Retains the active thumb mounting.
 * Thumb movement or whole-finger spread beyond mounting tolerance, or a moderately
 * different flat, aligns the palm while retaining finger mountings and cannot seed
 * a later remount. Every successful capture zeros the angle readout for the trained
 * hands at the selected flat. Close matches can compensate independent M11
 * finger-sensor changes. Use explicit remount to
 * replace a thumb mounting. The exported profile retains its enrollment zero.
 * All selected hands commit together. Poll normal R capture info and diagnostics. */
HEX_GLOVE_API int hex_mocap_start_guarded_profile_r(HexMocapHandle handle,int hand_mask,float seconds);
/** After a successful guarded R, bits 0/1 indicate trained hands with changed local
 * sensor references. Independent palm alignment and precise-angle zeroing alone
 * leave those bits clear. Zero otherwise. */
HEX_GLOVE_API int hex_mocap_get_profile_r_changed_mask(HexMocapHandle handle);

/** Hands with a mounting zero from completed or imported gesture calibration (1=left, 2=right).
 * A plain flat-hand R alone does not establish a gesture calibration. */
HEX_GLOVE_API int hex_mocap_get_profile_zero_mask(HexMocapHandle handle);

/** Set struct_size. Returns 1 on read, 0 for invalid handle/output. Check state for the outcome. */
HEX_GLOVE_API int hex_mocap_get_r_capture_info(HexMocapHandle handle, HexMocapRCaptureInfo* info);
/** Latest R request. Set struct_size and version=1. Returns 1 on read, 0 for invalid
 * handle, output size or version. See HexMocapRDiagnosticStage and HexMocapRDiagnosticReason. */
HEX_GLOVE_API int hex_mocap_get_r_capture_diagnostic(HexMocapHandle handle, HexMocapRCaptureDiagnostic* diagnostic);

HEX_GLOVE_API HexMocapHandle hex_mocap_create(HexGloveHandle glove);
HEX_GLOVE_API void hex_mocap_destroy(HexMocapHandle handle);

/** Pinch-priority estimate settings in degrees of combined PIP+DIP travel.
 * finger=0/1/2 selects index/middle/ring; both hands share each setting.
 * start is in [0,80], width in [1,60], start+width<=180, and
 * 90/(185-start-width/2)<=0.95. This prior is not an independent DIP measurement.
 * Changes apply on the next fresh frame and preserve R. Returns 0 during R,
 * seven-step, precision or contact capture, or for invalid input, without changes.
 * New profiles save these parameters; older profiles use the current defaults.
 */
HEX_GLOVE_API int hex_mocap_set_pip_priority_config(HexMocapHandle handle,int finger,float start,float width);
/** Return 0 for invalid finger, null or aliased output pointers, leaving outputs unchanged. */
HEX_GLOVE_API int hex_mocap_get_pip_priority_config(HexMocapHandle handle,int finger,float* out_start,float* out_width);

/** Cancel sampling without changing the previous R calibration. */
HEX_GLOVE_API int hex_mocap_cancel_r(HexMocapHandle handle);

HEX_GLOVE_API int hex_mocap_set_thumb_g_standard(
    HexMocapHandle handle, int hand, const float* root_xyzw4, const float* tip_xyzw4);

HEX_GLOVE_API int hex_mocap_get_hand_calib_results(
    HexMocapHandle handle, int hand, HexMocapHandCalibResults* out);

HEX_GLOVE_API void hex_mocap_set_palm_process_enable(
    HexMocapHandle handle,
    int enable_skew,
    int enable_adaptive_symmetry,
    int enable_range_clamp,
    int enable_adaptive_thumb);

/* Q17: six gestures with seven ABI phases. Keep the same natural flat hand
 * through phase 1 (5 s sensor R) and phase 2 (2 s of new open ROM data).
 * For the first gesture, show progress 5*p/7 then (5+2*p)/7. Keep the
 * original completed_steps bits. Next: fist and four finger contacts.
 * Each contact is one claw hold on M7 or separate
 * pinch and claw holds on M11. Each selected hand uses its measured layout.
 * Release is allowed between holds. Only observed poses are recorded.
 * The current model need not close during capture; publishing requires a separate audit.
 * Little-finger timeouts preserve observations and never silently skip it.
 * Older entry points and saved calibration modes retain their original policy. */
HEX_GLOVE_API int hex_mocap_seven_step_begin_endpoints(HexMocapHandle handle, int hand_mask);
/* v1 is 56 bytes. Returns per-hand phase and observed endpoint counts only;
 * no real transition trajectory is claimed. Also succeeds with phase 0 during
 * the three basic stages of an active Q16/Q17 workflow. */
HEX_GLOVE_API int hex_mocap_get_contact_endpoint_status(HexMocapHandle handle, int hand, HexMocapContactEndpointStatus* status);

HEX_GLOVE_API int hex_mocap_seven_step_cancel(HexMocapHandle handle);
HEX_GLOVE_API int hex_mocap_seven_step_get_state(HexMocapHandle handle, HexMocapSevenStepState* state);

#ifdef __cplusplus
}
#endif

