# 正式上位机使用的 FBX 辅助接口

Windows x64 的独立 HexQtFbxView.dll 配合 Qt 6.5.3 MSVC Release 使用。先部署同目录的 HexaCercleGlove.dll。头文件和以下 3 个入口单独计数。[控件声明](library/include/hex_glove/hex_qt_fbx_view.h)

| 函数 | 输入 | 输出与返回值 |
| --- | --- | --- |
| `hex_qt_fbx_configure_default_model` | mocap 为已创建的动捕句柄。新会话在校准前调用。 | 1 表示默认模型映射配置成功；0 表示失败。 |
| `hex_qt_fbx_set_input_layout` | mocap 为动捕句柄；hand 为 0 左或 1 右；layout 为 7 或 11。按实际手套布局设置。 | 1 表示源骨架布局设置成功；0 表示设置失败，检查手侧、布局及会话。 |
| `hex_qt_fbx_get_idle_pose` | hand 为 0 左或 1 右；out 为调用方提供的 HexMocapDisplayPose，调用前填写 struct_size。 | 1 表示已写入该手待机姿态；0 表示读取失败。待机模型姿态可用于设备尚未提供实时帧时的显示。 |

这些返回值表达对应模型操作的结果。设备连接阶段、校准进度和手部跟踪状态由[手套主库](SDK_PARAMETERS.zh-CN.md)提供。

## 控件嵌入示例

Windows x64 配合 Qt 6.5.3 MSVC Release 可运行随包的 Qt FBX 示例。示例在 Qt GUI 线程用独立控件的 hex_qt_fbx_create 创建 QWidget，父窗口拥有控件。hex_qt_fbx_set_pose 接受控件指针、手侧 0 或 1 和带 struct_size 的显示姿态，返回 1 表示赋值成功、0 表示失败。给指定手传空姿态可恢复待机形态。两个控件函数由随包 HexQtFbxView.dll 提供。

[FBX 示例及编译入口](../examples/qt_fbx_embed/main.cpp) · [Qt 编译步骤](../examples/README.md)
