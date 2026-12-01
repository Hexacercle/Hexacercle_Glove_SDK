# SDK 接入示例

| 示例 | 用途 |
| --- | --- |
| [`sdk_quickstart`](sdk_quickstart/main.cpp) | 连接单个接收器，查看基础状态、姿态和关节角 |
| [`external_snapshot`](external_snapshot/main.cpp) | 一次更新后读取左右手快照，导出 CSV 或 JSONL |
| [`partner_workflow`](partner_workflow/main.cpp) | 单接收器或双有线的自动连接、重连、档案绑定和状态事件 |
| [`python_quickstart`](python_quickstart/main.py) | 用 `ctypes` 读取设备姿态 |
| [`mujoco_sdk_skeleton`](mujoco_sdk_skeleton/main.py) | MuJoCo 21 节点显示和离线检查 |
| [`qt_skeleton_viewer`](qt_skeleton_viewer/main.cpp) 与 [`qt_fbx_embed`](qt_fbx_embed/main.cpp) | Windows MSVC Qt 上位机和三维控件接入 |

## 编译 C++ 示例

以下命令从发布包根目录运行。CMake 从 `接口文档/library` 选择与目标系统及编译器匹配的库。各目标使用不同的构建目录。

```powershell
cmake -S examples -B build-msvc -G "Visual Studio 17 2022" -A x64
cmake --build build-msvc --config Release
.\build-msvc\Release\external_snapshot.exe COM3
.\build-msvc\Release\partner_workflow.exe --wired COM12 COM14 .\profiles

cmake -S examples -B build-mingw -G Ninja -DCMAKE_CXX_COMPILER=g++ -DCMAKE_BUILD_TYPE=Release
cmake --build build-mingw
.\build-mingw\external_snapshot.exe COM3
```

```bash
cmake -S examples -B build-linux -DCMAKE_BUILD_TYPE=Release
cmake --build build-linux
./build-linux/external_snapshot /dev/ttyUSB0
./build-linux/partner_workflow --wired /dev/ttyUSB0 /dev/ttyUSB1 ./profiles
```

GNU/Linux ARM 可在目标机器运行同一套 Linux 命令。交叉编译时另建构建目录并传入相应的 `CMAKE_TOOLCHAIN_FILE`。在 Android 应用中使用对应 ABI 的 `.so`，并接入 USB Host/JNI。[Android 接入](../接口文档/ANDROID_INTEGRATION.zh-CN.md)

Windows MinGW 示例使用 Ninja，以支持交付包中的中文目录名。请将 `ninja` 和 MinGW 的 `g++` 加入 `PATH`，或在配置时指定它们的绝对路径。

端口名按实际设备替换。`external_snapshot` 支持 `--profile`、`--r`、`--csv` 和 `--jsonl` 等参数。连接后需要有效的真实帧才能产出跟踪数据。

## Python 与 Qt

从 [库文件说明](../接口文档/library/README.zh-CN.md) 找到和 Python 进程架构匹配的动态库。下面分别使用 Windows MSVC 和 GNU/Linux x64 的文件。

```powershell
python examples/python_quickstart/main.py COM3 --lib 接口文档/library/windows-x64-MSVC/HexaCercleGlove.dll
```

```bash
python3 examples/python_quickstart/main.py /dev/ttyUSB0 --lib 接口文档/library/linux-x64/libHexaCercleGlove.so
```

MuJoCo 示例默认加载相邻的 `xgf_skeleton.json`。安装 `numpy`、`mujoco` 后，可加 `--check` 离线检查 SDK 和模型，可加 `--profile` 恢复兼容的个人档案。Qt 的编译和运行见 [Qt FBX 接入](../接口文档/QT_FBX_INTEGRATION.zh-CN.md)。
