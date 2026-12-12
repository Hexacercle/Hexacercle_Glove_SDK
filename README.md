# Hexacercle 手套 SDK · 12.12 公开版 · 125 项

手套主库公开 125 个 C 接口，包含设备连接、骨架读取、校准、角度、档案、动画、录制、回放与广播编码。Windows、Linux、Android 采用同一接口清单。本版更新无线接收器启动和串口解析，稳定性算法修订号为 `2026120403`。部署时按文件 SHA-256 核对实际库。

- [接入说明](接口文档/README.zh-CN.md) · [逐接口参数手册](接口文档/SDK_PARAMETERS.zh-CN.md) · [返回值速查](接口文档/SDK_RESULTS.zh-CN.md) · [数值状态码字典](接口文档/SDK_STATUS.zh-CN.md) · [接口清单](接口文档/接口清单.txt)
- [调试指南](接口文档/DEBUGGING.zh-CN.md) · [10 组示例与编译说明](examples/README.md) · [C/C++ 头文件](接口文档/library/include/hex_glove)
- Windows 使用与应用编译器匹配的 x64 SDK。MinGW 使用 windows-x64，Visual Studio 使用 windows-x64-MSVC。Windows 的保留接口沿用原有导出序号。
- Linux 提供 x64、ARM64、ARMv7hf。Android 提供 arm64-v8a、armeabi-v7a、x86、x86_64，原生库按 ABI 放到应用的 jniLibs 目录。
- 随 Windows MSVC 包附独立 FBX 控件。控件配合 Qt 6.5.3 MSVC Release 使用。[Qt FBX 接入](接口文档/QT_FBX.zh-CN.md)

正式 Qt 上位机请使用应用随附的 SDK。客户可用本包中的 Qt 查看器和 FBX 示例。

[触觉手套 SDK](https://fulai-sensing.github.io/glove) 可与本 SDK 配合使用。

[下载仓库 ZIP](https://github.com/Hexacercle/Hexacercle_Glove_SDK/archive/refs/heads/main.zip) 后解压，即可从包根目录运行示例。
