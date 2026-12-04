# Hexacercle 手套 SDK · 12.04 R3.1 GitHub 公开版

2026 年 12 月 4 日发布。原生修订号 `2026120403`。支持 Windows x64、GNU/Linux x64 / ARM64 / ARMv7hf 和 Android 四种 ABI。

R3.1 更新公开说明及文件清单，九个原生库沿用 R3 修订号。M7 和 M11 共用每手 21 个显示节点。GitHub 版暂不附 URDF。点击 Code → Download ZIP 下载，解压后即可自检或导出骨骼 JSON。按平台部署时直接复制相应的库目录，无需再解压平台 ZIP。

Hexacercle motion capture glove SDK with prebuilt libraries, C headers, and C++ and Python examples. For an offline check, run `python examples/sdk_doctor/main.py` from this directory.

## 首次接入

1. 按宿主进程架构和编译器选库。C/C++ 的头文件搜索目录设为 `接口文档/library/include`。Windows 两个工具链的主库同名，请分别部署。[平台与依赖](接口文档/library/README.zh-CN.md)
2. 在 SDK 根目录运行 `python examples/sdk_doctor/main.py`。核对实际库路径、修订号及 `OFFLINE_OK`。连接后用 `--port COM3` 或 `--left-port COM12 --right-port COM14` 检查输入。用实际串口替换示例端口。[调试指南](接口文档/DEBUGGING.zh-CN.md)
3. 需要驱动手模型时，读取每手 21 个局部或世界四元数。运行 `python examples/external_snapshot/main.py COM3 --pose-dir poses` 可导出左右手最新姿态。[骨骼读取与示例](接口文档/12.04说明文档.md)

## 从 12.04 修订号 2026120402 升级

- 替换主库、导入库和头文件。新增 `hex_mocap_profile_layouts` 查询左右手型号，`hex_mocap_board_encode` 从完整档补生成板包。可用 `python examples/sdk_doctor/main.py --profile user.hexprofile` 离线核验档案。[查询型号与补生成板包](接口文档/PROFILE_FILES.zh-CN.md)
- 双手 Q17 会等另一手采完再切换动作。端点等待位为 `0x4000`。Windows Qt 查看器按手显示等待原因与档案保存结果。[校准提示](接口文档/Q17.zh-CN.md)

## 从 12.03 升级还需了解

- 替换实际加载的动态库、头文件和对应导入库。C 接口名称和调用方式保持兼容。应用可调用 `hex_mocap_get_stability_revision()` 核对新库。
- M7 深弯时保留手指相对手掌的横摆，单掐模型对接近和离开掐合点的补偿作逐指限速。新建 Q17 时，M7 每指一次掐合，M11 每指先捏后掐。按手显示提示和完成状态。[校准与重试](接口文档/Q17.zh-CN.md)
- 新写出的板载包总长最多 **29,999 字节**。读取 M7 模式 5 / 6 时需升级读板端主库。旧双端档可继续加载。[档案与点表](接口文档/PROFILE_FILES.zh-CN.md)

## 接口与示例

| 任务 | 文档 |
| --- | --- |
| 查参数、返回值、状态码 | [接口索引](接口文档/README.zh-CN.md) · [参数](接口文档/EXTERNAL_API_PARAMETERS.zh-CN.md) · [状态码](接口文档/STATUS_CODES.zh-CN.md) |
| 自动重连、按手读取快照、区分来源 | [上位机接入](接口文档/PARTNER_INTEGRATION.zh-CN.md) · [快照](接口文档/EXTERNAL_INTEGRATION.zh-CN.md) · [逻辑编号](接口文档/SOURCE_ID.zh-CN.md) |
| Android USB Host 或串口 | [Android 接入](接口文档/ANDROID_INTEGRATION.zh-CN.md) |
| C++、Python、MuJoCo、Qt 显示 | [示例用法](examples/README.md) · [Windows Qt 控件](接口文档/QT_FBX_INTEGRATION.zh-CN.md) |

## 本版验证范围

- Windows 两个工具链各通过 30 项选定回归，GNU/Linux x64 在虚拟机中通过 12 项离线测试。
- GNU/Linux ARM64 和 ARMv7hf 在仿真中各通过 11 项。50 Hz 双手回放触发停滞超时。调整 M11 回放间隔至 20 Hz 和提前掐合时间后，两种架构各通过七个同步场景。目标板的实时性能仍需实测。
- Android 四种 ABI 已验证链接和 ELF 加载段对齐。本轮没有用实体手套、Android 设备或 ARM 板卡验证。

## 相关 SDK 与问题反馈

[触觉手套 SDK](https://fulai-sensing.github.io/glove) 可配合本 SDK 使用。提交 [GitHub Issue](https://github.com/Hexacercle/Hexacercle_Glove_SDK/issues) 时请注明平台、SDK 修订号、接口返回值和复现步骤。日志请先移除设备编码、个人路径和校准数据。

## 使用与分发

公开包提供头文件、示例和预编译库。SDK 二进制的使用与分发条款由项目方另行说明。依赖库的权利说明见[许可目录](接口文档/library/licenses/)。
