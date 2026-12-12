# 12.12 公开 SDK 调试指南

在 SDK 根目录运行自检。先核对实际加载的库路径和 SHA-256，再按需要连接设备。示例使用 Python 标准库。

```sh
python examples/sdk_doctor/main.py --json -
python examples/sdk_doctor/main.py --port COM8 --hand both --timeout 8 --json -
python examples/sdk_doctor/main.py --wired COM12 COM14 --timeout 8 --json -
```

离线结果的 `ok=true` 表示可以加载库并初始化会话。指定端口后，`ok=true` 表示观察到所请求手侧的新输入。用 `--lib` 指向应用实际加载的库进行复查。使用 `--profile` 可检查已有的匹配档案能否导入。

## 查连接与采集

| 现象 | 读取什么 | 下一步 |
| --- | --- | --- |
| 启动返回 0 | 调用 `hex_partner_get_status`，读取 `last_error`、`port_error_stage`、`platform_error_code` | 先查[返回值](SDK_RESULTS.zh-CN.md)，再看阶段和对应平台的系统码 |
| 启动返回 1，未见数据 | 持续调用 `hex_partner_tick`。检查连接状态和新手帧位 | 返回 1 表示请求受理。确认状态进入在线，再读骨骼 |
| 阶段 2 或 3 | 查看系统码 | 先确认串口存在、应用有读写权限、无占用，检查驱动和 921600 波特设置 |
| 阶段 4 | 无线握手没有完成，系统码可能为 0 | 核对是否选中了无线接收器、线缆和供电。12.12 无线启动最多等待约 2 秒校验通道回复，随后最多等 500 毫秒读取可选接收器 ID，再启动数据流 |
| 已收到字节，协议帧数无增量 | `hex_glove_get_receive_diagnostics` 的校验错误、帧格式错误 | 对比同一会话的两次计数。核对端口、波特率和线缆，保留失败窗口的计数 |
| 已收到新帧，手骨静止 | 每手 `fresh_hand_mask`、`tracked_hand_mask`、姿态的 `tracked_mask`、时间戳和帧序号 | 核对手侧、R 和校准档。导出一帧 JSON 时核对每手 21 个节点及 `[x,y,z,w]` 顺序 |

端口阶段及 `HEX_PARTNER_*` 状态属于不同字段。掩码的位 0 代表左手，位 1 代表右手。现场报告附上平台、库 SHA-256、调用名、返回值、阶段和接收计数。提交前删去设备编码及个人路径。

[参数与结果](SDK_PARAMETERS.zh-CN.md) · [状态码字典](SDK_STATUS.zh-CN.md) · [示例命令](../examples/README.md)
