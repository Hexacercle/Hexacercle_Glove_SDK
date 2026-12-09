#pragma once
#include "hex_glove/hex_recording_api.h"
#ifdef __cplusplus
extern "C" {
#endif
typedef struct HexAnimationClip* HexAnimationHandle;
enum { HEX_ANIMATION_AUTO=0,HEX_ANIMATION_UNITY_JSON=1,HEX_ANIMATION_UNITY_CSV=2,
       HEX_ANIMATION_LOCAL=0,HEX_ANIMATION_WORLD=1,HEX_ANIMATION_PALM_LOCAL=2 };
typedef struct HexAnimationInfo {
    uint32_t struct_size,version,bone_count,source_space;
    uint64_t frame_count;
    double record_fps,duration_seconds;
    int64_t first_utc_ms,last_utc_ms;
} HexAnimationInfo;
typedef struct HexAnimationTransform {HexMocapVec3 position;HexQuat rotation;HexMocapVec3 scale;} HexAnimationTransform;
typedef struct HexAnimationFrameInfo {uint32_t struct_size;uint64_t frame_index;double time_seconds;int64_t utc_timestamp_ms;} HexAnimationFrameInfo;
typedef struct HexAnimationBoneInfo {uint32_t struct_size;int32_t parent_index,hand,display_slot;} HexAnimationBoneInfo;
/** Read existing Unity JSON/CSV. format=0 auto by extension; json_space is 0/1.
 * CSV obeys its space metadata. No source file is modified. JSON arrays retain
 * their hierarchy paths; absent optional scale defaults to one. Errors use
 * hex_recording_get_last_error. Clips are single-thread owned.
 */
HEX_GLOVE_API HexAnimationHandle hex_animation_open(const char* path_utf8,uint32_t format,uint32_t json_space);
/** Convert recorded FK/TRS to an editable/exportable clip; requires FK both hands. */
HEX_GLOVE_API HexAnimationHandle hex_animation_from_recording(HexReplayHandle replay);
HEX_GLOVE_API void hex_animation_close(HexAnimationHandle clip);
HEX_GLOVE_API int hex_animation_get_info(HexAnimationHandle clip,HexAnimationInfo* info);

/** Map hc_* names to 21 display slots and calculate complete SDK FK for Qt. */
HEX_GLOVE_API int hex_animation_get_display_pose(HexAnimationHandle clip,uint64_t index,int hand,HexMocapDisplayPose* pose);

HEX_GLOVE_API int hex_animation_seek_time(HexAnimationHandle clip,double seconds);
HEX_GLOVE_API int hex_animation_play(HexAnimationHandle clip,int loop);
HEX_GLOVE_API int hex_animation_pause(HexAnimationHandle clip);
HEX_GLOVE_API int hex_animation_set_speed(HexAnimationHandle clip,double speed);
HEX_GLOVE_API int hex_animation_get_state(HexAnimationHandle clip,HexReplayState* state);
/** Advances SDK clock; use state.frame_index with read_frame/get_display_pose. */
HEX_GLOVE_API int hex_animation_tick(HexAnimationHandle clip,double elapsed_seconds,HexAnimationFrameInfo* frame);
HEX_GLOVE_API int hex_animation_export_json(HexAnimationHandle clip,const char* path_utf8);
/** space=LOCAL or PALM_LOCAL; seven-column Unity format, plus optional local scales. */
HEX_GLOVE_API int hex_animation_export_csv(HexAnimationHandle clip,const char* path_utf8,uint32_t space);
/** Unity-compatible X-mirrored BVH Z/X/Y channels. blender=1 also rotates Y/Z;
 * timestamp_column=1 appends original UTC just like current Unity exporter.
 * Matches Unity's rest localPosition offsets and localRotation channels. Scale
 * and animated non-root translation have no channels and are not preserved.
 */
HEX_GLOVE_API int hex_animation_export_bvh(HexAnimationHandle clip,const char* path_utf8,int blender,int timestamp_column);
/** Standalone FBX 7.4 ASCII skeleton+TRS animation, Unity axes/metres converted
 * to right-handed Y-up centimetres. No Unity object or mesh is synthesized.
 */
HEX_GLOVE_API int hex_animation_export_fbx(HexAnimationHandle clip,const char* path_utf8);
#ifdef __cplusplus
}
#endif
