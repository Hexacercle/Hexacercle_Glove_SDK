# SDK 接入示例

| 示例 | 用途 |
| --- | --- |
| [C 快速入门](sdk_quickstart/main.c) | 离线创建手套、动捕和连接会话，读取初始化后的连接阶段 |
| [Python 快速入门](python_quickstart/main.py) | 用 ctypes 连接手套，读取跟踪帧和掌心位置 |
| 双手快照 · [Python](external_snapshot/main.py) / [C++](external_snapshot/main.cpp) | 用一次连接轮询读取双手；导出骨骼 JSONL。Python 版还支持角度 CSV 和左右手骨骼 JSON |
| [C++ 连接工作流](partner_workflow/main.cpp) | 无线接收器、双有线、自动重连、端口绑定档案、连接事件和新帧统计 |
| [SDK 自检](sdk_doctor/main.py) | 检查动态库、可见串口、档案导入、连接状态、接收统计和[两手型号及尺码](../接口文档/DEBUGGING.zh-CN.md#model-debug)，可导出 JSON |
| [MuJoCo 骨架显示](mujoco_sdk_skeleton/main.py) | 查看每手 21 个节点，附骨架模型和离线加载检查 |
| [Qt 骨架查看器](qt_skeleton_viewer/main.cpp) | 连接手套，显示左右手骨架和连接状态 |
| [Qt FBX 控件嵌入](qt_fbx_embed/main.cpp) | 在 Qt 窗口中嵌入随包的 Windows MSVC FBX 控件 |
| [档案点表导出](calibration_points/export_calibration_points.py) | 从已保存的校准档案导出点表，无需连接手套 |
| [无线设备标识](source_id/__init__.py) | 读取无线接收器 ID，并生成左右手的逻辑来源标识 |

## C 和 C++

下列命令从 SDK 根目录执行。Windows 用与目标库匹配的 x64 编译器，Linux 可使用对应架构的 GCC 或 Clang。

```powershell
cmake -S examples -B build-msvc -G "Visual Studio 17 2022" -A x64
cmake --build build-msvc --config Release
.\build-msvc\Release\sdk_quickstart.exe
.\build-msvc\Release\partner_workflow.exe --self-test
.\build-msvc\Release\partner_workflow.exe --wired COM12 COM14 --profile-dir .\profiles
.\build-msvc\Release\external_snapshot.exe COM3 --profile .\device.hexprofile
```

MinGW 请使用 Ninja 和 MinGW x64 工具链。Linux 可运行 `cmake -S examples -B build -DCMAKE_BUILD_TYPE=Release`、`cmake --build build` 和 `./build/partner_workflow /dev/ttyUSB0`。连接工作流及 C++ 快照示例轮询约 10 秒；C++ 快照将 JSONL 写到标准输出。实际串口和档案路径按设备替换。

## Python

使用与动态库架构一致的 Python 3.8 或更新版本。Windows x64 请用 64 位 Python。默认加载本机架构的随包主库，也可用 `--lib` 指定路径。自检默认离线加载库、枚举端口、初始化会话并检查硬件报告缓存。指定连接参数才尝试连接手套。实时示例可指定接收器、使用 `--wired LEFT RIGHT` 或自动搜索接收器。连接后需要有效的新鲜跟踪帧才能输出骨架。角度 CSV 还需要当前帧具备有效角度零位。

```text
python examples/sdk_doctor/main.py
python examples/python_quickstart/main.py --check
python examples/python_quickstart/main.py COM3 --profile device.hexprofile
python examples/external_snapshot/main.py COM3 --profile device.hexprofile --pose-dir poses --jsonl motion.jsonl --csv angles.csv
python examples/mujoco_sdk_skeleton/main.py --check
```

双手快照将最新有效骨架写入 `poses/left.json` 或 `poses/right.json`，可作为含 URDF 版本中转换脚本的输入。运行 MuJoCo 窗口需要 `numpy` 和 `mujoco`，使用 `python examples/mujoco_sdk_skeleton/main.py --port COM3`。离线 `--check` 可验证 SDK 和骨架文件，无需安装图形依赖。

当前示例通过公开的 `hex_partner_*` 和动捕接口读取硬件、姿态与角度。离线档案检查调用 `hex_mocap_profile_import`。

## Qt

配置 CMake 时加 `-DHEX_BUILD_QT=ON`，并把 `-DCMAKE_PREFIX_PATH` 指向 Qt 安装目录。Windows MSVC x64 使用 Qt 6.5.3 可同时编译 `qt_skeleton_viewer` 和 `qt_fbx_embed`。运行时配置 Qt 运行库及平台插件，或使用 Qt 的 `windeployqt --release`。两个程序均支持 `--self-test` 进行离线检查。FBX 示例调用随包的独立组件，接口说明见 [Qt FBX 接入](../接口文档/QT_FBX.zh-CN.md)。

[125 项接口参数与返回值](../接口文档/SDK_PARAMETERS.zh-CN.md) · [状态码](../接口文档/SDK_STATUS.zh-CN.md)
