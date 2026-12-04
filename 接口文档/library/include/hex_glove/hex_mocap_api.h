#pragma once

/**
 * Motion-capture / skeleton solve API (separate from raw hex_glove_* ingest).
 *
 * Pose slots hold Unity world target rotations; thin shell applies
 * parent-inverse to localRotation.
 *
 * Human-readable API doc (keep in sync when adding exports):
 *   docs/API.md
 * Stage string: hex_mocap_get_stage()
 */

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

/** Init requires caller struct_size. Definition init is an explicitly synthetic
 * reference hand. set_definition uploads model bind/PIP neutral and clears R.
 * All setters validate fully before mutation. hand is 0=left or 1=right.
 */
HEX_GLOVE_API int hex_mocap_skeleton_definition_init(HexMocapSkeletonDefinition* definition, int hand);
HEX_GLOVE_API int hex_mocap_set_skeleton_definition(HexMocapHandle handle, int hand, const HexMocapSkeletonDefinition* definition);
HEX_GLOVE_API int hex_mocap_get_skeleton_definition(HexMocapHandle handle, int hand, HexMocapSkeletonDefinition* definition);
HEX_GLOVE_API int hex_mocap_hand_shape_init(HexMocapHandShape* shape);
HEX_GLOVE_API int hex_mocap_set_hand_shape(HexMocapHandle handle, int hand, const HexMocapHandShape* shape);
HEX_GLOVE_API int hex_mocap_get_hand_shape(HexMocapHandle handle, int hand, HexMocapHandShape* shape);
/** Explicit personal shape; locks geometry against contact fitting and ring calibration.
 * Stored in binary profiles v21. Change dimensions before recalibrating contact. */
HEX_GLOVE_API int hex_mocap_set_measured_hand_shape(HexMocapHandle handle, int hand, const HexMocapHandShape* shape);
/** Query effective personal geometry; caller sets struct_size. No sensor length measurement.
 * Set is atomic, rejects edits during calibration, and invalidates dependent contact fits
 * on actual changes. Identical requests are no-ops. Lengths 2..200 mm, root axes +/-300 mm.
 * While enabled, change detailed geometry instead of changing the legacy HandShape. */
HEX_GLOVE_API int hex_mocap_get_personal_geometry(HexMocapHandle handle, int hand, HexMocapPersonalGeometry* geometry);
HEX_GLOVE_API int hex_mocap_set_personal_geometry(HexMocapHandle handle, int hand, const HexMocapPersonalGeometry* geometry);
HEX_GLOVE_API int hex_mocap_get_personal_geometry_status(HexMocapHandle handle, int hand, HexMocapPersonalGeometryStatus* status);
/** Configure a fixed prior for automatic refinement (enabled=1) or lock a hand
 * against automatic edits (enabled=0). Does not immediately change geometry.
 * Configure before seven_step_begin; references/results persist in v28 profiles. */
HEX_GLOVE_API int hex_mocap_set_auto_geometry_reference(HexMocapHandle handle, int hand, const HexMocapPersonalGeometry* reference);
HEX_GLOVE_API int hex_mocap_get_auto_geometry_reference(HexMocapHandle handle, int hand, HexMocapPersonalGeometry* reference);
HEX_GLOVE_API int hex_mocap_get_auto_geometry_state(HexMocapHandle handle, HexMocapAutoGeometryState* state);
/** Explicitly label the prompted pose as fingertip-to-fingertip contact. */
HEX_GLOVE_API int hex_mocap_auto_geometry_capture(HexMocapHandle handle);
HEX_GLOVE_API int hex_mocap_auto_geometry_skip(HexMocapHandle handle);
/** Rest-pose world dimensions in mm: five chain lengths, palm-root to middle MCP,
 * index MCP to little MCP. Includes authored/root scale; not skin-surface lengths. */
HEX_GLOVE_API int hex_mocap_get_hand_dimensions(HexMocapHandle handle, int hand, float mm7[7]);
/** v2 dimensions in mm: thumb MCP-IP-tip (excludes CMC-MCP), other four MCP-PIP-DIP-tip;
 * palm model anchor -> middle MCP; index MCP -> little MCP. Bone pivot spans,
 * not skin measurements or radiographic maximum bone lengths. */
HEX_GLOVE_API int hex_mocap_get_hand_anatomical_dimensions(HexMocapHandle handle, int hand, float mm7[7]);
HEX_GLOVE_API int hex_mocap_get_display_pose(HexMocapHandle handle, int hand, HexMocapDisplayPose* pose);
// Live presentation only. Call once per display tick after hex_mocap_update.
// A freely moving thumb may be interpolated between solved tracking samples.
HEX_GLOVE_API int hex_mocap_get_live_render_pose(HexMocapHandle handle, int hand, HexMocapDisplayPose* pose);
/** Copy last normalized input; 0 before the first update, output unchanged.
 * Pass struct_size=sizeof(HexMocapInputFrame). Preserve version in recordings.
 */
HEX_GLOVE_API int hex_mocap_get_input_frame(HexMocapHandle handle, HexMocapInputFrame* frame);
/** Versioned portable little-endian profile with checksum, not encryption.
 * Export: call with buffer=NULL, capacity=0 to query required_size; then allocate.
 * Import validates full payload before atomic replacement of calibration/config.
 * Import and load detect HXMPCR01 archives or HXGBPF01 (.hxb) packages by magic.
 * Lossless packages retain all archive bytes. A Q17 board package preserves
 * runtime observations and substitutes archived preview target rotations.
 * M7 Q17 saves can use HXGBPF01 modes 5/6 to fit 30,000 bytes. These modes
 * require an M7-capable board-package decoder on the host reading the board.
 * Package lengths, XZ CRC64, reconstructed SHA-256 and the profile checksum
 * are checked before import. Memory export returns only the full HXMPCR01 bytes.
 * Runtime filters, input timeline and transport ownership are not serialized.
 */
HEX_GLOVE_API int hex_mocap_profile_export(HexMocapHandle handle, void* buffer, uint32_t capacity, uint32_t* required_size);
HEX_GLOVE_API int hex_mocap_profile_import(HexMocapHandle handle, const void* buffer, uint32_t size);
/** List a full or board profile without replaying gesture fits or changing a session.
 * On success (1), layouts[0,1] are left/right, 7 or 11, or 0 for no saved
 * reference. This checks the checksum and hand records only. Always use
 * profile_import for full validation before applying a calibration. */
HEX_GLOVE_API int hex_mocap_profile_layouts(const void* buffer, uint32_t size, int32_t layouts[2]);
/** Read-only Q17 calibration point table for a source profile imported into this
 * session or a committed calibration. UTF-8 JSON, including the terminating NUL
 * in required_size. Query with NULL,0. Returns 0 for non-Q17/no captured
 * endpoints, invalid input, or a short buffer. The table distinguishes retained
 * observations from the fitted model's interior nodes. This local derivative
 * cannot be passed to profile_import. See docs/CALIBRATION_POINTS.md. */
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
HEX_GLOVE_API int hex_mocap_profile_load(HexMocapHandle handle, const char* path_utf8);
/** Rebuild a board package directly from a previously validated full HXMPCR01
 * archive. Does not read or change a live session. Checks the source envelope
 * and checksum and verifies decoding of the package. Provide 29,999 output bytes.
 * Returns bytes written, -1 for invalid arguments/envelope, -2 if no compliant
 * package can be produced, -3 for short output, -4 for an internal error.
 * Output is unchanged on failure. */
HEX_GLOVE_API int hex_mocap_board_encode(const void* source, uint32_t size, void* output, uint32_t capacity);
/** Atomically install a prevalidated fixed thumb-contact residual field (JSON v1).
 * Only restored quality-15 local replay is supported. Feature references must
 * match its current base model. Rejects active calibration/capture and invalid
 * parameters without changing the session. Pass json=nullptr,size=0 to clear.
 * This API does not fit a model or write a file; profile export retains it.
 * JSON: version, feature_reference_root/tip=[x,y,z,w], protection, release,
 * width, points=[[6 feature values]], segments=[[[6 a],[6 b]]],
 * centers=[[6 feature values]], coefficients=[[9 double coefficients]].
 * Optional preserve_points=[[6 values]], preserve_protection and
 * preserve_release must be supplied together. They smoothly retain the base
 * calibration near established contacts. This field uses current source only
 * and does not alter the base correction filter history on install/clear.
 * At most 128 centers and 4096 support points/segments, total JSON <=2 MiB. */
HEX_GLOVE_API int hex_mocap_set_thumb_refinement_json(HexMocapHandle handle, int hand,
                                                    const char* json, uint32_t size);

/** Current Unity contact curve/weighted CCD-sample fit. Default gate mode
 * preserves current Unity SmoothStep argument semantics; experimental mode 1
 * normalizes angle thresholds. Existing Unity issue is documented separately.
 */
HEX_GLOVE_API int hex_mocap_contact_calibration_init(HexMocapContactCalibration* calibration);
HEX_GLOVE_API int hex_mocap_set_contact_calibration(HexMocapHandle handle, int hand, int finger, const HexMocapContactCalibration* calibration);
HEX_GLOVE_API int hex_mocap_get_contact_calibration(HexMocapHandle handle, int hand, int finger, HexMocapContactCalibration* calibration);
HEX_GLOVE_API int hex_mocap_fit_contact_calibration(const HexMocapContactFitSample* samples, uint32_t count, int finger, HexMocapContactCalibration* calibration);
HEX_GLOVE_API int hex_mocap_evaluate_contact_extra(const HexMocapContactCalibration* calibration, float mcp_deg, float dip_deg, float distal_bend_deg, float* weight, float* pip_extra_deg);
/** GloveContactReplay sensor-space path matching and local residuals. */
HEX_GLOVE_API int hex_mocap_contact_match(const HexMocapContactSample* samples, uint32_t count, const HexMocapContactInput* input, float previous_position, HexMocapContactMatch* match);
HEX_GLOVE_API int hex_mocap_contact_residual(const HexMocapContactSample* samples, uint32_t count, const HexMocapContactMatch* match, int joint, const HexQuat* live_local, HexQuat* residual, int32_t* has_driven);
/** Weighted ridge + one Huber pass, ported from GloveLinearThumbDrive. */
HEX_GLOVE_API int hex_mocap_fit_thumb_linear_model(const HexMocapContactSample* samples, uint32_t count, HexMocapThumbLinearModel* model);
HEX_GLOVE_API int hex_mocap_evaluate_thumb_linear_model(const HexMocapThumbLinearModel* model, HexMocapThumbLinearState* state, int joint, const HexQuat* driven_local, const HexQuat* source_local, HexQuat* output);
/** Upload 0 to clear, or 8..HEX_MOCAP_MAX_CONTACT_TRAJECTORY_SAMPLES
 * valid closed/driven samples per finger. No implicit downsampling. */
HEX_GLOVE_API int hex_mocap_set_contact_trajectory(HexMocapHandle handle, int hand, int finger, const HexMocapContactSample* samples, uint32_t count);
/* Copy committed observations only. NULL/0 queries count; short buffers fail
 * without modifying samples. Reads never advance calibration or filtering. */
HEX_GLOVE_API int hex_mocap_get_contact_trajectory(HexMocapHandle handle,int hand,int finger,HexMocapContactSample* samples,uint32_t capacity,uint32_t* count);
/** Copy the current capture's complete retained observations, including rows
 * preserved after a failed commit until retry/cancel replaces them. NULL/0
 * queries count; a short buffer fails without writing samples and still
 * reports the required count. Reads never fit, filter, or advance calibration.
 */
HEX_GLOVE_API int hex_mocap_get_contact_capture_samples(HexMocapHandle handle,int hand,HexMocapContactSample* samples,uint32_t capacity,uint32_t* count);
/** Continuous motion observations. anchors_only=1 counts flat-R/fist anchors;
 * 0 counts all observations. Returns -1 for invalid arguments. */
HEX_GLOVE_API int hex_mocap_get_motion_sample_count(HexMocapHandle handle,int hand,int anchors_only);
HEX_GLOVE_API int hex_mocap_get_contact_state(HexMocapHandle handle, int hand, HexMocapContactState* state);
/** SDK geometric capture needs model + R. Legacy sessions use 8 samples / 12
 * degrees; the current display pipeline selects the Unity 150 total / 120
 * close / 2.5 mm / 36 degrees / 8 s preparation preset unless explicitly set.
 * CCD stores <=4 mm residual trajectories. Failed commit keeps capture active.
 * Current original M11 captures allow either the lifetime or last-150-fresh
 * close ratio; total/close sample floors remain lifetime counts. The original
 * wizard retains each hand only after complete motion plus its stable end
 * hold. It reports interrupted/stalled captures instead of waiting forever.
 * Only its little-finger coverage is reduced to 24 degrees / 40 percent;
 * retained-row precision and the final all-finger replay audit are unchanged.
 */
HEX_GLOVE_API int hex_mocap_contact_capture_config_init(HexMocapContactCaptureConfig* config, int preset);
HEX_GLOVE_API int hex_mocap_set_contact_capture_config(HexMocapHandle handle, int hand, const HexMocapContactCaptureConfig* config);
HEX_GLOVE_API int hex_mocap_get_contact_capture_config(HexMocapHandle handle, int hand, HexMocapContactCaptureConfig* config);
HEX_GLOVE_API int hex_mocap_get_contact_capture_status(HexMocapHandle handle, int hand, HexMocapContactCaptureStatus* status);
HEX_GLOVE_API int hex_mocap_get_contact_replay_diagnostic(HexMocapHandle handle, int hand, HexMocapContactReplayDiagnostic* status);
/* Resume only an audited local failure. Retains all original observations and
 * revalidates every finger against the 2mm target and bounded-excursion
 * policy (95 percent, 120ms, 5mm peak) before committing. */
HEX_GLOVE_API int hex_mocap_contact_supplement(HexMocapHandle handle, int hand_mask);
HEX_GLOVE_API int hex_mocap_get_contact_quality(HexMocapHandle handle, int hand, HexMocapContactQuality* quality);
/* Retry selected hands of the active contact step; other hands retain progress.
 * Q17 keeps completed raw endpoints: resume the missing pose, or recompute if
 * both were collected. It never automatically repeats a failed fit. Older
 * modes retain their original selected-finger recapture semantics. */
HEX_GLOVE_API int hex_mocap_contact_retry(HexMocapHandle handle, int hand_mask);
/* Explicitly discard and reacquire both endpoints of the current finger for
 * selected Q17 hands. Allowed only while that contact step is paused (state 4).
 * Keeps other fingers, unselected hands and whole-session cancel rollback.
 * Starts a new bounded preparation/capture attempt; never invoked automatically.
 * Returns 0 without mutation if the request or current input is unavailable. */
HEX_GLOVE_API int hex_mocap_contact_recapture(HexMocapHandle handle, int hand_mask);
HEX_GLOVE_API int hex_mocap_contact_capture_begin(HexMocapHandle handle, int hand, int finger);
HEX_GLOVE_API int hex_mocap_contact_capture_end(HexMocapHandle handle, int hand, int commit);

HEX_GLOVE_API int hex_mocap_driver_config_init(HexMocapDriverConfig* config, int preset);
HEX_GLOVE_API int hex_mocap_set_driver_config(HexMocapHandle handle, const HexMocapDriverConfig* config);
HEX_GLOVE_API int hex_mocap_get_driver_config(HexMocapHandle handle, HexMocapDriverConfig* config);
HEX_GLOVE_API int hex_mocap_get_hand_driver_state(HexMocapHandle handle, int hand, HexMocapHandDriverState* state);
/** Clear runtime R/filter/layout for selected hands; retain bind/G/profile configuration. */
HEX_GLOVE_API int hex_mocap_reset_hand_tracking(HexMocapHandle handle, int hand_mask);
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
/** Opt in to bounded fingertip correction on completed Q17 profiles for both hands.
 * Set to 0/1 (default 0). Applies to tracking samples after calibration and
 * survives profile imports. Independent of the opposition/wrist assist setting. */
HEX_GLOVE_API int hex_mocap_set_calibrated_pair_precision_enabled(HexMocapHandle handle, int enabled);

/** Session-wide playback switch for both hands (0/1, default 1). Takes effect
 * on the next tracking sample. With both playback options off, endpoint profiles keep their
 * per-digit calibrated drive without target selection, tip closure or wrist
 * contact assistance. Calibration capture and saved profiles are unaffected. */
HEX_GLOVE_API int hex_mocap_set_opposition_assist_enabled(HexMocapHandle handle, int enabled);
HEX_GLOVE_API int hex_mocap_get_opposition_assist_enabled(HexMocapHandle handle, int* enabled);
/** SDK owns timing and fresh-frame checks; advance by calling update/update_frame. */
HEX_GLOVE_API int hex_mocap_start_r_capture(HexMocapHandle handle, int hand_mask, float seconds);
/* After flat-hand R, hold a natural fist for the requested duration (0.5–5 s).
 * Uses fresh, stable M7 fingertip samples. Accepts a left/right mask of 1–3
 * containing only M7 hands. The existing R states report progress.
 * Success commits all selected hands together and persists in the profile. */
HEX_GLOVE_API int hex_mocap_m7_start_fist_capture(HexMocapHandle handle, int hand_mask, float seconds);
HEX_GLOVE_API int hex_mocap_m7_get_fist_capture(HexMocapHandle handle, HexMocapRCaptureInfo* info);
HEX_GLOVE_API int hex_mocap_m7_cancel_fist_capture(HexMocapHandle handle);
/** Flat-hand R after rewearing: rebuild mounting zeros, preserve personal motion/ROM. */
HEX_GLOVE_API int hex_mocap_start_r_capture_remount(HexMocapHandle handle, int hand_mask, float seconds);
/** Capture a stable flat pose against a saved gesture calibration. At least one selected
 * hand must own a saved gesture zero. Protected sensor orientations must remain within
 * 15 degrees of that hand's original palm-relative neutral. The whole pair is committed
 * atomically only after validation; saved gesture zeros remain the export references.
 * Other selected hands capture a normal flat R. Poll get_r_capture_info for completion. */
HEX_GLOVE_API int hex_mocap_start_profile_flat_r(HexMocapHandle handle,int hand_mask,float seconds);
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
/** Start a session-only remount transaction before starting a timed remount R.
 * At least one selected hand must have a complete Q17 profile. After independent
 * verification, accept=1 commits the current wear, accept=0 restores the prior
 * wear. Export always retains the original Q17 calibration reference. */
HEX_GLOVE_API int hex_mocap_begin_wear_reference(HexMocapHandle handle, int hand_mask);
/** Hands with a mounting zero from completed or imported gesture calibration (1=left, 2=right).
 * A plain flat-hand R alone does not establish a gesture calibration. */
HEX_GLOVE_API int hex_mocap_get_profile_zero_mask(HexMocapHandle handle);
/** Restore the selected saved mounting zeros without capturing input. Returns 1 on success.
 * Rejects missing/incompatible references and active calibration without changing either hand. */
HEX_GLOVE_API int hex_mocap_restore_profile_zero(HexMocapHandle handle, int hand_mask);
/** Available hands from the most recent successful full timed R on this
 * still-connected session. A profile import alone never applies these samples. */
HEX_GLOVE_API int hex_mocap_get_recent_wear_r_mask(HexMocapHandle handle);
/** After confirming the gloves have stayed on, reuse the saved stable IMU
 * samples with the current Q17 model. Success opens a provisional wear
 * transaction. Verify the contacts and finish it with finish_wear_reference. */
HEX_GLOVE_API int hex_mocap_begin_wear_from_recent_r(HexMocapHandle handle, int hand_mask);
HEX_GLOVE_API int hex_mocap_finish_wear_reference(HexMocapHandle handle, int accept);

/** Refine one finger's palm-relative mounting neutral during a pending wear
 * check. hand is 0/1, finger is 0=index through 3=little. Keep the same
 * personal flat pose for 2 s; poll get_r_capture_info for 2=complete or
 * 3=failed. A change above 5 degrees from the full remount is rejected.
 * The caller must verify a new touch and release before accepting the wear. */
HEX_GLOVE_API int hex_mocap_begin_wear_finger_neutral(HexMocapHandle handle, int hand, int finger);
HEX_GLOVE_API int hex_mocap_get_r_capture_info(HexMocapHandle handle, HexMocapRCaptureInfo* info);
/** Read diagnostics for the latest R request; set struct_size and version=1. */
HEX_GLOVE_API int hex_mocap_get_r_capture_diagnostic(HexMocapHandle handle, HexMocapRCaptureDiagnostic* diagnostic);
HEX_GLOVE_API int hex_mocap_filter_quaternion(const HexQuat* input, HexMocapKalmanState* state);

HEX_GLOVE_API HexMocapHandle hex_mocap_create(HexGloveHandle glove);
HEX_GLOVE_API void hex_mocap_destroy(HexMocapHandle handle);
HEX_GLOVE_API int hex_mocap_update(HexMocapHandle handle);
/** Offline session only: create(NULL), upload bind, update_frame, begin/end R.
 * Returns 0 on invalid input without modifying the session. No serial required.
 * To rewind create a new session. V1 layout is sticky; V2 resets R on change.
 */
HEX_GLOVE_API int hex_mocap_update_frame(HexMocapHandle handle, const HexMocapInputFrame* frame);
/** ABI additions version; independent from historical stage name. */
HEX_GLOVE_API uint32_t hex_mocap_get_api_version(void);
HEX_GLOVE_API uint32_t hex_mocap_get_capabilities(void);
/** 1=filled, 0=null/incorrect size, leaving output unchanged. */
HEX_GLOVE_API int hex_mocap_get_abi_info(HexMocapAbiInfo* info);
/** World rotations. Return 0 for invalid hand, null buffer, or invalid pose. */
HEX_GLOVE_API int hex_mocap_get_hand_world_xyzw(HexMocapHandle handle, int hand, float* out_xyzw64);
HEX_GLOVE_API int hex_mocap_get_display_world_xyzw(HexMocapHandle handle, int hand, float* out_xyzw84);
/** 0 = historical M9 PIP/DIP formulas; 1 = current Unity M11 distal-remain drive (default).
 * M7 V1 retains historical synthesis. M7 V2/live uses real root/NewNode input.
 * Contact residual curves are configured by set_contact_calibration. Its
 * default gate preserves current Unity behavior; normalized thresholds are
 * explicit experimental mode. This does not claim full Unity visual parity.
 */
HEX_GLOVE_API int hex_mocap_set_finger_drive_mode(HexMocapHandle handle, int mode);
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
/** Pure scalar part of current Unity PIP/DIP drive; degrees. */
HEX_GLOVE_API int hex_mocap_solve_distal_bend(float distal_bend_deg, float contact_extra_deg,
    float* out_pip_deg, float* out_dip_deg);
HEX_GLOVE_API int hex_mocap_begin_r(HexMocapHandle handle, int hand_mask);
HEX_GLOVE_API int hex_mocap_end_r(HexMocapHandle handle);
/** Cancel sampling without changing the previous R calibration. */
HEX_GLOVE_API int hex_mocap_cancel_r(HexMocapHandle handle);
HEX_GLOVE_API int hex_mocap_get_skeleton(HexMocapHandle handle, HexSkeletonPose* out_pose);
HEX_GLOVE_API int hex_mocap_get_joint_angles(HexMocapHandle handle, HexJointAngles* out_angles);

HEX_GLOVE_API int hex_mocap_get_hand_local_xyzw(HexMocapHandle handle, int hand, float* out_xyzw64);
HEX_GLOVE_API int hex_mocap_get_hand_angles(HexMocapHandle handle, int hand, float* out_flex16, float* out_abd16);

HEX_GLOVE_API int hex_mocap_set_bind_world(HexMocapHandle handle, int hand, const float* xyzw64);
HEX_GLOVE_API int hex_mocap_set_pip_neutrals(HexMocapHandle handle, int hand, const float* xyzw20);
HEX_GLOVE_API int hex_mocap_set_thumb_g_standard(
    HexMocapHandle handle, int hand, const float* root_xyzw4, const float* tip_xyzw4);
HEX_GLOVE_API void hex_mocap_set_dt(HexMocapHandle handle, float dt_seconds);
HEX_GLOVE_API void hex_mocap_set_finger_delta(HexMocapHandle handle, float finger_delta_01);

HEX_GLOVE_API int hex_mocap_set_display_recorder_ids(HexMocapHandle handle, int hand, const int32_t* ids21);
HEX_GLOVE_API int hex_mocap_get_display_recorder_ids(HexMocapHandle handle, int hand, int32_t* out_ids21);
HEX_GLOVE_API int hex_mocap_get_display_joint_count(void);
HEX_GLOVE_API int hex_mocap_get_display_local_xyzw(HexMocapHandle handle, int hand, float* out_xyzw84);

HEX_GLOVE_API int hex_mocap_set_hand_calib_results(
    HexMocapHandle handle, int hand, const HexMocapHandCalibResults* in);
HEX_GLOVE_API int hex_mocap_get_hand_calib_results(
    HexMocapHandle handle, int hand, HexMocapHandCalibResults* out);
HEX_GLOVE_API int hex_mocap_clear_hand_calib_results(
    HexMocapHandle handle, int hand, uint32_t clear_flags);

/** M3: window bone uniform scales x21 (1=unchanged). */
HEX_GLOVE_API int hex_mocap_get_display_bone_scale(HexMocapHandle handle, int hand, float* out_scale21);

/**
 * M6: tip-contact gate (per frame). finger_or_neg1=-1 off; style_or_neg1=-1 use calib.
 * blend01 ≈ Unity tipContactHabitWriteBlend when active.
 * bias_scale01 ≈ Unity ComputeTipContactPipBiasProximity01（近距权重，关闸时传 0）。
 */
HEX_GLOVE_API int hex_mocap_set_tip_contact_gate(
    HexMocapHandle handle, int hand, int finger_or_neg1, int style_or_neg1, float blend01);

HEX_GLOVE_API int hex_mocap_set_tip_contact_gate_ex(
    HexMocapHandle handle, int hand, int finger_or_neg1, int style_or_neg1,
    float blend01, float bias_scale01);

/** 0=关角区 auto（默认）；1=开（不推荐，握拳易误开 tip 专家式）。 */
HEX_GLOVE_API void hex_mocap_set_tip_auto_gate(HexMocapHandle handle, int enable);

/** 同步校准角区 + habitWriteBlend 到 C++。 */
HEX_GLOVE_API void hex_mocap_set_tip_habit_params(
    HexMocapHandle handle,
    float mcp_min_deg, float mcp_max_deg,
    float dip_min_deg, float dip_max_deg,
    float habit_blend01);

/**
 * Unity 只上传指尖世界坐标（xyz×5=15：拇/食/中/无/小），DetectTipPinch 在 C++。
 */
HEX_GLOVE_API int hex_mocap_set_tip_world_positions(
    HexMocapHandle handle, int hand, const float* xyz15);

HEX_GLOVE_API int hex_mocap_get_tip_contact_gate(
    HexMocapHandle handle, int hand, int* finger_or_neg1, float* blend01, float* bias_scale01);

/** φ 节段骨长比例 ×15：拇/食/中/无/小 × 近中远（宿主写 localPosition）。 */
HEX_GLOVE_API int hex_mocap_get_phi_segment_ratios(HexMocapHandle handle, float* out_ratios15);

HEX_GLOVE_API int hex_mocap_set_thumb_yaw_rom(
    HexMocapHandle handle, int hand,
    float yaw_open_deg, float yaw_closed_deg,
    float bend_open_deg, float bend_closed_deg);

HEX_GLOVE_API void hex_mocap_set_palm_process_enable(
    HexMocapHandle handle,
    int enable_skew,
    int enable_adaptive_symmetry,
    int enable_range_clamp,
    int enable_adaptive_thumb);

HEX_GLOVE_API int hex_mocap_get_retarget_flex(
    HexMocapHandle handle, int hand, float* out_flex16);

/**
 * 多步校准编排（ROM → 拇指 YawROM → 对指习惯 → 环长）。
 * Unity 只调 begin/advance/skip/commit_ring；采样在 hex_mocap_update 内自动喂角。
 * step：0 Idle 1 NeedR 2 FlexRom 3 ThumbYaw 4 TipHabit 5 NeedRing 6 Done 7 Cancelled
 */
HEX_GLOVE_API int hex_mocap_calib_flow_begin(
    HexMocapHandle handle, int hand, int do_thumb_yaw, int do_tip_habit, int do_ring);
HEX_GLOVE_API int hex_mocap_calib_flow_notify_r_done(HexMocapHandle handle, int hand);
HEX_GLOVE_API int hex_mocap_calib_flow_advance(HexMocapHandle handle, int hand);
HEX_GLOVE_API int hex_mocap_calib_flow_skip(HexMocapHandle handle, int hand);
HEX_GLOVE_API int hex_mocap_calib_flow_cancel(HexMocapHandle handle, int hand);
HEX_GLOVE_API int hex_mocap_calib_flow_commit_ring(
    HexMocapHandle handle, int hand,
    const float* measured_mm4, const float* model_mm4,
    float palm_measured, float palm_model);
HEX_GLOVE_API int hex_mocap_calib_flow_get_state(
    HexMocapHandle handle, int hand, int* out_step, float* out_progress01,
    char* status_utf8, int status_cap);

HEX_GLOVE_API int hex_mocap_estimate_pip_tip_contact(
    int tip_style, float mcp_abs_deg, float dip_abs_deg, float* out_pip_deg);

HEX_GLOVE_API uint32_t hex_mocap_get_status(HexMocapHandle handle);
/* Bit 0 left, bit 1 right: a new device frame was consumed by the last update. */
HEX_GLOVE_API uint32_t hex_mocap_get_fresh_hand_mask(HexMocapHandle handle);
/** Uses HandController timings: flat/open/fist 5/5/10 seconds (55% preparation),
 * then four pad-to-tip pinch trajectories: 8 s preparation and at least 8 s
 * capture, 55% contact coverage, 22 degree motion of thumb/MCP/DIP/flex.
 * Source Unity coverage window is 18 mm; retained complete-pose observations
 * require <=12 mm residual. Movement reduces 150/120 frame gates to 48/36.
 * Static contact does not complete a trajectory. Replay knots are stored at
 * 60 ms intervals independently of per-frame quality / fit samples.
 * Call ordinary update/update_frame; no Unity sampling or IK is required.
 * Start requires selected hands online with model definitions. Cancel restores
 * the pre-run SDK profile and invalidates R; capture R again before resuming.
 */
HEX_GLOVE_API int hex_mocap_seven_step_begin(HexMocapHandle handle, int hand_mask);
/* Original Assets calibration/drive algorithm (persisted algorithm=2):
 * flat/open/fist 5/5/10 seconds, contact preparation 8 seconds, live CCD
 * capture and affine-thumb/trajectory replay. Default API unchanged. */
HEX_GLOVE_API int hex_mocap_seven_step_begin_original_ui(HexMocapHandle handle, int hand_mask);
/* Q17: flat/open/fist, then one claw hold per finger on M7, or separate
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
/* 825 per-finger offset calibration. Uses the shared seven-step status/cancel
 * API; profile export includes its algorithm and all runtime corrections. */
HEX_GLOVE_API int hex_mocap_825_begin(HexMocapHandle handle, int hand_mask);
/* 0=modern trajectory, 2=original Assets calibration/replay, 825=offset workflow. */
HEX_GLOVE_API int hex_mocap_get_calibration_algorithm(HexMocapHandle handle,int hand);
HEX_GLOVE_API int hex_mocap_seven_step_cancel(HexMocapHandle handle);
HEX_GLOVE_API int hex_mocap_seven_step_get_state(HexMocapHandle handle, HexMocapSevenStepState* state);
HEX_GLOVE_API const char* hex_mocap_get_stage(void);

#ifdef __cplusplus
}
#endif

#include "hex_glove/mocap_output_sync.h"
