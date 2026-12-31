# 12.31 公开 SDK 调试指南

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
| [阶段 4](SDK_STATUS.zh-CN.md#port-stage) | 检查启动命令、清空输入和握手读写。无线通道回复无效或超时时系统码可能为 0 | 核对接收器端口、供电和线缆。无线启动最多等待约 2 秒取得有效通道回复，随后最多等 500 毫秒读取可选 ID。仅 ID 未返回仍会启动数据流 |
| 阶段 5 | 接收线程创建失败 | 检查程序是否重复创建会话，核对线程数和系统可用内存 |
| 已收到字节，协议帧数无增量 | `hex_glove_get_receive_diagnostics` 的校验错误、帧格式错误 | 对比同一会话的两次计数。核对端口、波特率和线缆，保留失败窗口的计数 |
| 已收到新帧，手骨静止 | `HexPartnerStatus.fresh_hand_mask`、姿态的 `valid_mask` 和 `tracked_mask`、时间戳和帧序号 | 核对手侧、R 和校准档。导出一帧 JSON 时核对每手 21 个节点及 `[x,y,z,w]` 顺序 |

端口阶段及 `HEX_PARTNER_*` 状态属于不同字段。掩码的位 0 代表左手，位 1 代表右手。现场报告附上平台、库 SHA-256、调用名、返回值、阶段和接收计数。提交前删去设备编码及个人路径。

<a id="id-debug"></a>
## 接收器 ID 为空或始终不变

1. 确认使用无线接收器，查询使用同一会话的 `HexGloveHandle`。为 ID 准备至少 7 字节，返回 1 后按六位字符串读取。返回 0 时清除界面上的旧值，单独检查开流状态。双有线模式使用端口和手侧区分来源。
2. 只收到手数据时，继续更新会话并在应用时限内复查。无线 ID 回复可选。缺失时可临时显示端口和手侧，稍后再绑定[逻辑编号](README.zh-CN.md#receiver-id)。
3. `hex_glove_send_command(glove, 5)` 返回 1 只表示命令已写入。它会保留缓存。紧接着读到的 ID 可能来自上一条回复，不能作为本次应答的证据。避免每帧重复发命令。更换接收器时重新建立会话并核对绑定。

<a id="frame-debug"></a>
## 有连接但手指不动

先检查所有读取调用的返回值。将输出结构清零，对含 `struct_size` 的结构填写实际大小，返回 0 就丢弃该次输出。建议在同一会话的两次采样之间持续更新约一秒，按下表比较增量。

| 观察结果 | 下一步 |
| --- | --- |
| `bytes` 增长，`frames` 不增长 | 查看 `checksum_mismatches` 和 `framing_errors` 是否增加，检查波特率、串口与线缆。协议错误计数不能换算为丢包率。 |
| `frames` 增长，目标手的 `rotations` 不增长 | 握手回复也可能增加帧数。按左指根、左指尖、右指根、右指尖依次检查索引 0、1、2、3，确认手侧、供电和开流。 |
| 刚开流时掌部和指尖都有数据，仍没有骨架新帧 | 严格对齐模式下，首包接收时刻不同可能暂时没有共同采样时刻。保持开流并继续 `hex_partner_tick`，等后续样本到达，查看目标手的 `fresh_hand_mask` 位。若持续为 0，分别比较两组接收时间及计数，找出停止更新的一组。 |
| 原始数据在变，应用反复显示同一帧 | 同一线程先调用 `hex_partner_tick`，再查 [fresh_hand_mask 和 last_fresh_age_ms](SDK_STATUS.zh-CN.md#input-freshness)。分别对比原始帧的 `root_timestamp_ms`、`tip_timestamp_ms` 和对应序号。 |
| 手侧有新帧，个别节点不动 | 读取显示姿态，核对 `frame_sequence` 和 `timestamp_ms`，再看节点的 `valid_mask` 与 `tracked_mask`。检查手侧、档案和零位。 |

<a id="model-debug"></a>
## 型号、尺码或序号看起来不对

自检报告的 `hardware.left` 和 `hardware.right` 分别记录了硬件查询结果。`read_ok=false` 表示未能读取，先检查动态库和接口版本。`read_ok=true` 时再查看 `valid`、`layout`、`glove_model`、`glove_size` 和 `revision`。这些是最近一次硬件报告的快照。未收到报告时 `valid=false`，`layout=0`，型号和尺码均为 -1。旧库未提供型号字段时，自检将型号标记为 -1。`ok` 取决于加载或数据流检查，离线检查仍可返回 `ok=true`。请先连接对应手，结合 `observed_hand_mask` 判断本次是否收到该侧新帧。

- 误把 M7 标成 M11 时，先查 `layout`。例如 `layout=7`、`glove_model=3`、`glove_size=0` 表示 M7 Pro S 版、S 码。`3` 在[产品枚举](SDK_STATUS.zh-CN.md#HexGloveProductLine)中表示 M11 Pro S，两个字段的数值不能混用。
- 型号或尺码缺失时，先查 `revision` 是否有更新，保留未知值 -1。检查实际加载的库路径及 SHA-256，避免旧库与新头文件混用。
- 有线 02/34 旋转帧中，`root_sequence` 和 `tip_sequence` 分别取两路接收计数的低 8 位。255 后回到 0 属于正常现象。结合[主机接收时间和新帧掩码](SDK_STATUS.zh-CN.md#input-freshness)判断是否停流。

<a id="endpoint-debug"></a>
## 端点标定停住或失败

| 现象 | 排查与处理 |
| --- | --- |
| 启动返回 0 | 检查手掩码、实时输入、传感器布局与源骨架映射。确认没有其他采集任务。M7 需要真实指尖输入。 |
| 平掌后进度回到零 | 先读 `step`。1 变 2 时保持同一平掌，等待新的活动范围采样。界面按[六动作示例](README.zh-CN.md#q17)合并两段进度。 |
| 接触时一侧在等 | 分手查端点 `pending_mask & 16384u`。非零表示等待另一手。按另一手的 `phase` 继续操作，避免重启。 |
| 进度停在 99% | 若 `state=1` 且 `pending_mask & 4096u` 非零，正在回放校验。继续更新会话。仅凭进度到顶不能判定完成。 |
| `state=4` | 记录 `pending_mask`。`2048` 表示超时，`65536` 表示缺少姿态，`16777216` 和 `33554432` 分别标记左、右手失败。各位可以同时出现。 |

若失败发生在 `step=4..7`，恢复输入后可用 [hex_mocap_contact_recapture](SDK_PARAMETERS.zh-CN.md#hex_mocap_contact_recapture) 重采本次选中手中的一侧或两侧。返回 1 后继续轮询。返回 0 时保留诊断，检查手侧和输入。要放弃整轮时调用 [hex_mocap_seven_step_cancel](SDK_PARAMETERS.zh-CN.md#hex_mocap_seven_step_cancel)，成功后状态变为 3。平掌 R 的独立状态码另见[平掌 R 诊断](#r-debug)。

<a id="r-debug"></a>
## 快速排查平掌 R

先用 `sdk_doctor` 确认输入。例如，单只右手连接 COM8 时运行 `python examples/sdk_doctor/main.py --port COM8 --hand right --timeout 8 --json -`。`observed_hand_mask` 为 2 或 3 表示这次检查收到了右手新帧。校准结果仍需在应用中读 [R 状态](SDK_STATUS.zh-CN.md#HexMocapRCaptureState)。

| 现象 | 先查什么 | 处理方法 |
| --- | --- | --- |
| 启动返回 0 | 是否已有 `state=1` 的采集 | 已在采样时重复提交会保留原请求和诊断。否则立即读取本次诊断，核对手掩码、时长、输入和档案 |
| 状态或诊断读取返回 0 | 句柄、输出指针、`struct_size` | 用对应结构的 `sizeof`，诊断另设 `version=1`。丢弃失败调用的输出 |
| 进度停在 99% | `state` 与 `hex_partner_get_timing` 的 `last_fresh_age_ms` | 若仍在采样，保持平掌并持续更新。请求时长结束后，稳定采样最多可额外等待约 5 秒。不要循环重新启动 |
| 失败，原因 2、3、4 或 9 | 缺少输入、手不可用、超时或数据过期 | 查 `failed_hand` 和接收计数。单手只选已连接的那一侧。检查对应手的指根与指尖数据是否都在更新 |
| 失败，原因 5、6 或 7 | 无样本、样本不足或抖动过大 | 记录 `samples`、`inliers`、`span_ms` 和 `age_ms`。确认数据连续，再保持手掌和手指静止重试 |
| 失败，原因 13 或 20 | 缺少有效参考，或平掌与档案偏差过大 | 13 时核对档案版本和手侧，检查 `hex_mocap_get_profile_zero_mask`。20 时检查指套有无扭转，恢复建档时的平掌姿势 |
| 已完成，变化掩码为 0 | `state=2` 与 `hex_mocap_get_profile_r_changed_mask` | 仅对齐手掌或角度读数归零时可返回 0，无需因此重采 |

重试前记录 `attempt`、`hand_mask`、`state`、`stage`、`reason`、`failed_hand` 和 `fresh_hand_mask`。以 `attempt` 区分各轮，参见[诊断原因表](SDK_STATUS.zh-CN.md#HexMocapRDiagnosticReason)及[调用示例](README.zh-CN.md#flat-r)。

[参数与结果](SDK_PARAMETERS.zh-CN.md) · [状态码字典](SDK_STATUS.zh-CN.md) · [示例命令](../examples/README.md)
