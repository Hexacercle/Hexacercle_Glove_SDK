# 12.31 公开 SDK 示例验证记录

九套主库均导出 [125 个 C 接口](../接口文档/接口清单.txt)，名称和签名与 12.24 一致。首次接入可从[无线连接与骨架读取](../接口文档/README.zh-CN.md)的 12 个常用函数开始，按[平台与依赖](../接口文档/library/README.zh-CN.md)选择主库。

## 快速复核

1. 在 SDK 根目录执行 `python examples/sdk_doctor/main.py --json -`，确认 `library` 指向目标平台的库。将 `library_sha256` 与根目录 `SHA256SUMS.txt` 中该路径的值核对，十六进制字母大小写不影响比较。
2. 未指定端口时，`ok=true` 表示离线初始化成功。连接时请另查 `observed_hand_mask`、`rotations` 和 `hardware`。`hardware.left` 和 `hardware.right` 的 `read_ok`、`valid` 都为真时再判读该手的布局、型号及尺码。
3. 若连接成功但画面不更新，检查 [新帧和跟踪状态](../接口文档/SDK_STATUS.zh-CN.md#input-freshness)。多接收器请按[来源逻辑编号](../接口文档/README.zh-CN.md#receiver-id)区分数据。

## 验证范围

| 环境 | 完成的检查 |
| --- | --- |
| Windows x64，MinGW 和 MSVC | 核对 125 项链接、原导出序号和 DLL 加载路径。运行 C 快速入门、C++ 连接工作流自测、Python 入门、外部快照及 MuJoCo 离线检查。用本地测试档案检查导入 |
| Windows x64，MSVC | Qt 骨骼查看器和 FBX 控件嵌入示例通过离线自测 |
| Linux x64 | 无网络虚拟机中验证 125 项接口加载和 C 快速入门 |
| Linux ARM64、ARMv7hf 和 Android 四种 ABI | 核对主库架构、导出名称及交叉链接。Android 加载段按 16 KiB 对齐 |

首页提到的 Ubuntu 22.04 实机验证属于历史记录。本次未连接实体手套，未在 Ubuntu 实机、原生 ARM 板或 Android 设备上复测。离线检查不覆盖 USB 权限、串口时序和实际佩戴效果。公开包不附个人档案。

[运行示例](README.md) · [连接与校准排障](../接口文档/DEBUGGING.zh-CN.md) · [参数与返回值](../接口文档/SDK_PARAMETERS.zh-CN.md)
