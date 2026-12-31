# SDK 库文件与平台选择

12.31 公开 SDK 提供九套主库，统一导出 125 个 C 接口。按平台 ZIP 解压后可使用对应的头文件、动态库和示例。

C/C++ 头文件搜索目录统一设为 `library/include`。`hex_glove/hex_partner_api.h` 提供连接控制，`hex_glove/hex_mocap_api.h` 提供骨架姿态，`hex_glove/hex_angles_api.h` 提供关节角计算。SDK 使用 C ABI，示例以 C++17 编译。

| 目标 | `library` 下的目录 | 链接文件 | 运行时文件 |
| --- | --- | --- | --- |
| Windows x64 · MinGW-w64 | `windows-x64/` | `libHexaCercleGlove.dll.a` | `HexaCercleGlove.dll`、`libgcc_s_seh-1.dll`、`libstdc++-6.dll`、`libwinpthread-1.dll` |
| Windows x64 · MSVC | `windows-x64-MSVC/` | `HexaCercleGlove.lib` | `HexaCercleGlove.dll` 与随附的 MSVC x64 运行库 |
| GNU/Linux x86-64 | `linux-x64/` | `libHexaCercleGlove.so` | `libHexaCercleGlove.so` |
| GNU/Linux ARM64（AArch64） | `linux-arm64/` | `libHexaCercleGlove.so` | `libHexaCercleGlove.so` |
| GNU/Linux ARMv7（32 位 hard-float） | `linux-armv7hf/` | `libHexaCercleGlove.so` | `libHexaCercleGlove.so` |
| Android API 29+ | `android/arm64-v8a/`、`android/armeabi-v7a/`、`android/x86_64/`、`android/x86/` | ABI 对应的 `libHexaCercleGlove.so` | 放到应用的 `src/main/jniLibs/<ABI>/` |

Windows MinGW-w64 使用 GCC 15.2.0，Windows MSVC 使用 Visual Studio 2022 v143 x64 Release（`/MD`）。将 SDK DLL 及对应运行库放在 EXE 同目录。两套 SDK DLL 同名，请给不同工具链的应用使用各自独立的运行目录。MSVC 工程用 `.lib`，MinGW 工程用 `.dll.a`。

Ubuntu 上可用 `dpkg --print-architecture` 查看用户空间架构。`amd64` 对应 `linux-x64`，`arm64` 对应 `linux-arm64`，`armhf` 对应 `linux-armv7hf`。

Linux `.so` 与 Android `.so` 使用不同的系统 ABI。GNU/Linux ARM 设备请核对 `uname -m`、系统的用户空间位数和 libc。AArch64 库适用于 64 位 ARM 用户空间，ARMv7hf 库适用于 32 位 ARM hard-float 用户空间。GNU/Linux x64 主库导入的最高版本符号为 GLIBC 2.14、GLIBCXX 3.4.26、CXXABI 1.3.11；两个 GNU/Linux ARM 主库均为 GLIBC 2.17。选择部署环境时请核对相应运行库提供这些符号。Linux 链接时用 `-lHexaCercleGlove` 并设置相应的库目录。部署时可通过应用的 RPATH、系统库配置或 `LD_LIBRARY_PATH` 提供同一平台的 `.so`。

Windows Qt 三维控件使用 `windows-x64-MSVC/HexQtFbxView.lib` 和同目录 DLL，需要 Qt 6.5.3 MSVC x64 Release。部署方法见 [Qt FBX 接入](../QT_FBX.zh-CN.md)。Android API 29+ 应用按 ABI 选择库。依赖 USB 回调接口的宿主应使用支持该接口的 SDK 完整版。
