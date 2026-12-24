# 12.24 公开 SDK 示例验证记录

九套主库均导出 [125 个 C 接口](../接口文档/接口清单.txt)，名称和签名与 12.18 一致。请按[平台与依赖](../接口文档/library/README.zh-CN.md)选择主库。在 SDK 根目录运行 `python examples/sdk_doctor/main.py --json -`，检查输出中的 `library` 和 `library_sha256`，并与 `SHA256SUMS.txt` 里对应平台的记录核对。联机检查需使用自己的设备与校准档案，公开包不附个人档案。

| 环境 | 本版完成的检查 |
| --- | --- |
| Windows x64，MinGW 和 MSVC | 核对 125 项链接、导出序号和 DLL 加载路径。运行 C 快速入门、C++ 连接工作流自测、Python 入门、外部快照及 MuJoCo 离线检查。自检工具验证了本地测试档案的导入 |
| Windows x64，MSVC | Qt 骨骼查看器及 FBX 控件嵌入示例通过离线自测 |
| Linux x64 | 在无网络的 Linux 虚拟机内运行 125 项接口加载检查及 C 快速入门 |
| Linux ARM64、ARMv7hf 和 Android 四种 ABI | 核对主库架构、导出名称和交叉链接结果。Android 主库加载段按 16 KiB 对齐 |

首页列出的 Ubuntu 22.04 实机验证属于历史记录。本次未连接实体手套，也未在 Ubuntu 实机、原生 ARM 板或 Android 设备上复测。离线检查不覆盖 USB 权限、串口时序和实际佩戴效果。

[运行示例](README.md) · [连接与 R 校准排障](../接口文档/DEBUGGING.zh-CN.md) · [排查骨架停止更新](../接口文档/DEBUGGING.zh-CN.md#frame-debug)
