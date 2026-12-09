#pragma once

#include "hex_glove/hex_mocap_api.h"

class QWidget;

#if defined(HEX_QT_FBX_BUILD)
#define HEX_QT_FBX_API __declspec(dllexport)
#else
#define HEX_QT_FBX_API __declspec(dllimport)
#endif

extern "C" {
// Qt 6.5.3 MSVC x64 Release. Create and update on the Qt GUI thread.

// hand: 0 = left, 1 = right. Set pose->struct_size. Null pose restores standby.

// Read the built-in standby pose. Set out->struct_size before calling.
HEX_QT_FBX_API int hex_qt_fbx_get_idle_pose(int hand, HexMocapDisplayPose* out);

// Configure the bundled Unity rig on a fresh SDK mocap handle, before calibration.
// This installs the default M11 mapping. A matching profile can be loaded instead.
HEX_QT_FBX_API int hex_qt_fbx_configure_default_model(HexMocapHandle mocap);

// Select the source rig before calibration, or after a device layout change.
HEX_QT_FBX_API int hex_qt_fbx_set_input_layout(HexMocapHandle mocap, int hand, int layout);

}
