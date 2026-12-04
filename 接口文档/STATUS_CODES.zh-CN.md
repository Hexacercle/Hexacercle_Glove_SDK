# 12.04 R3 SDK 返回值与状态码速查

同一个数字在不同字段中有不同含义。记录失败时请写下**函数名、返回值、字段名和数值**。例如，`hex_partner_tick=1, phase=5, last_error=5` 表示本轮调用正常返回，但数据已中断。处理时应检查数据链路，而非把这次调用记作“连接正常”。

## 离线档案返回值与双手等待状态

| 接口或字段 | 含义与处理 |
| --- | --- |
| `hex_mocap_profile_layouts` | 1 表示查到型号，数组中的 0 为该侧无 R 参考。函数返回 0 表示查询失败。应用前再做完整导入 |
| `hex_mocap_board_encode` | 大于 0 为实际写入字节数。-1 参数或封装无效，-2 无合规板包，-3 输出过短，-4 内部异常。只处理正数长度。[编码示例](PROFILE_FILES.zh-CN.md) |
| `HexMocapContactEndpointStatus.pending_mask` 的位 16384 | 双手运行时等待对侧。用按位与检查，继续更新并查另一手的样本数。[逐手判定](Q17.zh-CN.md) |

## 先看哪个字段

| 遇到的情况 | 先查什么 | 如何判断 |
| --- | --- | --- |
| 创建句柄返回 `NULL` | 前置句柄、配置大小、配置内容 | 此时没有新句柄可供查询错误。先清零配置，设置 `struct_size`，确认初始化函数返回 1。partner 还要求 glove 空闲、端口有效。 |
| 直接打开端口返回 0 | `hex_glove_get_last_open_error`，双有线用 `hex_glove_get_last_wired_open_error` | 在下一次打开之前记录手侧、阶段和平台原始码。 |
| partner 连不上或突然没数据 | `get_status` 的 `phase/receiver_phase`、`operation_*`、`last_error`，以及 `get_event` | 连续调用 `tick`，保留第一次失败事件。再比较左右手的数据位和最近新帧年龄。 |
| external 包装函数返回 0 | 立刻调用 `hex_external_get_last_error` | 先保存 `code/message_utf8`。后续成功的 `get_frame`、`update` 等包装调用会把错误清为 0。 |
| 读取帧返回 1，手却不动 | 当前手的 `fresh_hand_mask`、`tracked_hand_mask`、`pose[hand].tracked_mask`，以及每手帧序号 | 重读同一缓存也会返回 1。只在所需手和节点有效、有新帧时更新模型。 |
| R 启动失败或进度停住 | `hex_mocap_get_r_capture_info`、`hex_mocap_get_r_capture_diagnostic` | 区分未能启动与启动后采样失败。详细诊断输入须同时设 `struct_size` 与 `version=1`。 |

通用约定：普通布尔返回值用 1/0；创建函数返回句柄；状态、掩码、事件轮询、字节数有独立约定。查询输出结构失败时不要使用该次输出。以下给出的码表对应本包，遇到未列数值请保留原值、头文件版号和实际加载的库版本。

## partner 连接和数据状态

`hex_partner_connect=1` 表示已接受请求。继续在同一线程传入非递减的单调毫秒值调用 `hex_partner_tick`。由 partner 管理期间，请勿对相同句柄额外调用 `start/abort/update`。

| `HexPartnerStatus.phase` | 含义和操作 |
| --- | --- |
| 0 `STOPPED` | 已停止。需要连接时调用 `connect`。 |
| 1 `SEARCHING` | 正在选择或尝试候选端口。查看 `port_utf8/attempts/failures` 和候选端口配置。 |
| 2 `CONNECTING` | 正在探测候选接收器。让手套开机并继续 `tick`。 |
| 3 `WAITING_DATA` | 已打开或请求恢复流，尚在等待可用数据。查看原始字节和四组旋转包是否增长。 |
| 4 `STREAMING` | 至少一手在超时窗口内有新数据。逐手检查 `streaming_hand_mask`；本轮新帧看 `fresh_hand_mask`。 |
| 5 `DATA_INTERRUPTED` | 端口仍打开，但有此前出数的手已掉线或超时，也可能是打开后等首帧超过 `data_timeout_ms`。查两手的计数和年龄，仍在出数的一侧可以有有效帧。 |
| 6 `RETRYING` | 等待自动重连。记录上一条失败事件与打开阶段，继续 `tick`，无需每轮再调用 `connect`。 |
| 7 `FAILED` | 连接流程失败。根据最近事件、端口阶段、原始码修复后，再发起连接。 |
| 8 `STREAM_PAUSED` | 已请求停止数据流，端口可仍然打开。这时新帧位为 0 属于预期行为。准备恢复时调用 `hex_partner_stream_control(h,1)`。 |

`receiver_phase` 是底层端口状态，单独解读：0 停止，1 搜索，2 已打开候选端口并探测，3 接收器已连接，4 等待重试，5 失败。例如 `receiver_phase=3` 可能同时出现 `phase=3、4、5、8`；要确认目标手正在传输，请查看数据位。

**手索引和掩码**　索引 0 为左手，1 为右手。手掩码中，值 1 表示左手，2 右手，3 双手，0 无手。判断某手用 `(mask & (1u << hand)) != 0`，要求多手全部满足用 `(mask & requested) == requested`。

| 字段 | 判读 |
| --- | --- |
| `online_hand_mask` | SDK 当前报告该手在线。在线仍可能没有可供骨骼更新的新旋转帧。 |
| `fresh_hand_mask`（partner） | 本次 tick 中有新输入且在线的手。一个空轮次是正常的。 |
| `streaming_hand_mask` | 在线、曾有新帧且距最近新帧在 `data_timeout_ms` 内的手。可在本轮无新帧时继续置位。 |
| `hex_partner_get_timing` | `last_fresh_age_ms[hand]` 表示最近一帧距状态时间的毫秒数，尚无可用时间为 -1。`hand_arrival_gap_ms` 为两手最近到达时间差的绝对值，两手时间不全时为 -1。`observed_hz` 是主机观测更新率。断开后应结合 `phase` 和掩码判断。 |
| `tracked_hand_mask/fresh_hand_mask`（external） | 跟踪位表示该手至少一个节点有跟踪；快照新帧位还要求该手有跟踪。具体关节看 `pose[hand].tracked_mask` 中对应节点的位。`valid_mask` 可包含模型定义的节点。 |
| `angle_valid_mask`（external） | 按手表示该轮的 15 个角度全部有效。仅在该手位置 1 时消费 `flexion_deg[hand]`。未置位时不要把数组的零值解释成伸直。 |

## partner 操作、事件与错误

`operation_kind` 标识最近一次受理的操作。0 无、1 连接、2 断开、3 标定、4 加载档案、5 保存档案、6 开流、7 停流。`operation_state` 为 0 空闲、1 运行、2 成功、3 失败、4 取消。失败时 `operation_error` 使用下表的 partner 错误码。记录 `operation_sequence` 并与操作类型配对，后续操作（包括标定后的自动保存）可能覆盖本栏。

- 连接和标定启动返回 1 后需持续推进并检查最终状态。显式档案加载/保存及流控在调用内报告结果。`tick` 负责推进流程，自身不会产生名为“tick”的操作记录。
- 流控参数 `start=1` 表示开流，`start=0` 表示停流。成功表示 SDK 已完成命令写入。恢复后要等待新帧才可输出。
- 某些请求在参数或状态检查时直接返回 0，未建立新的操作记录。此时看 `last_error`，不要把旧的 `operation_error` 当成本次失败原因。`last_error` 也可能随后由新事件改写，不宜当作持续健康指示灯。

配置默认开启自动加载/保存档案，而 `profile_dir_utf8` 初始为空。使用档案时先设置目录；不用档案时在创建 partner 前将 `auto_load_profile` 和 `auto_save_profile` 设为 0。否则接收器连接后可能反复收到失败事件和错误 13，即使手套仍有实时数据。

下表符号省略公共前缀 `HEX_PARTNER_`。`hex_partner_error_string(code)` 可返回英文文本。

| 码 | 名称 | 含义和下一步 |
| --- | --- | --- |
| 0 | OK | 此错误字段未报告错误。数据是否就绪仍看 phase 和手位。 |
| 1 | INVALID_ARGUMENT | 参数或调用时机不合法。核对句柄、手索引/掩码、时间是否倒退、是否已有操作运行。 |
| 2 | BAD_STRUCT_SIZE | 输出结构大小错误，或查询档案路径时缓冲区太小。核对头文件、对齐；路径按 `required` 分配。 |
| 3 | OPEN_FAILED | 打开、探测或连接流程失败，未归入更具体的端口错误。记录端口、尝试数、阶段和原始码。 |
| 4 | RECEIVER_LOST | 接收器端口已丢失。例如断开事件中的错误为 4。检查 USB、驱动和重连事件。 |
| 5 | DATA_TIMEOUT | 等不到首帧，或曾出数的手已离线/超时。按手查看接收计数和 `last_fresh_age_ms`。 |
| 6 | UPDATE_FAILED | 推进骨骼/快照或读取设备状态失败。核对句柄所属会话并收集接收诊断。 |
| 7 | R_START_FAILED | 请求的手未全部处于 streaming 状态，或底层拒绝启动 R。核对手掩码、时长和最近一次 R 诊断。 |
| 8 | R_FAILED | 已启动的 R 采样失败。记录 R 的 `stage/reason/failed_hand` 后再决定重试。 |
| 9 | CALIBRATION_FAILED | 引导标定的一步失败。读 `result/step[hand]/prompt_utf8[hand]`，确认当前步骤和输入。 |
| 10 | PROFILE_NOT_FOUND | 显式加载时没有该端口绑定的档案。确认绑定路径和端口顺序。自动加载可跳过不存在的档案。 |
| 11 | PROFILE_SAVE_FAILED | 查完整档和 最多 29,999 字节的板包是否成对写入，详见[校准档案、板载包与 Q17 点表](PROFILE_FILES.zh-CN.md)。保存、创建目录或替换档案失败。确认目录可写、有空间且文件未被锁定。 |
| 12 | PROFILE_LOAD_FAILED | 档案路径访问、读取或校验失败。检查路径、可读性和文件完整性。 |
| 13 | NO_PORT_BINDING | 尚未选定端口，或未设置 `profile_dir_utf8`。查询路径前先完成配置及连接。 |
| 14 | NO_FRESH_FRAME | 当前 tick 没有可编码的新帧。等待有新帧后再导出。 |
| 15 | ENCODE_FAILED | 旧版 UDP JSON 编码失败。先查询所需字节数，再于同一新帧用足够的缓冲区调用。 |
| 16 | PORT_NOT_FOUND | 系统找不到端口/设备路径。重新枚举端口，核对插拔后的名称。 |
| 17 | PORT_ACCESS_DENIED | 权限不足或端口被占用。关闭占用同一端口的软件并检查设备访问权限。 |
| 18 | PORT_CONFIG_FAILED | 打开后设置串口参数失败。检查驱动和端口是否支持所需配置。 |
| 19 | START_COMMAND_FAILED | 启动阶段（stage 4）失败，可涉及开流命令写入、清空输入或 ID 请求写入。检查端口可写性和回调返回值。 |
| 20 | STREAM_COMMAND_FAILED | 已连接时显式开/停流命令写入失败。检查是否掉线，记录流控事件和请求方向。 |

`hex_partner_get_event(h,after,&event)` 返回 **1** 时才可处理输出、把游标设为 `event.sequence` 并继续读。**2** 表示没有更新，**0** 表示句柄、输出指针或结构大小错误，这两种情况均不要处理旧输出。新会话游标从 0 起。本版本保留最近 32 条事件，落后时会返回最早仍保留的事件；若新序号大于上次序号加 1，请在日志标记中间有遗漏。

| `event.kind` | 含义 |
| --- | --- |
| 0 NONE | 无事件。正常无更新由 getter 返回 2 表示。 |
| 1 CONNECTED / 2 STREAM_STARTED | 1 表示端口打开；2 表示开始出流或流动的手位发生变化。 |
| 3 DATA_INTERRUPTED / 4 RETRYING / 5 FAILED | 数据中断、等待重试、失败事件。查看同条 `error/message_utf8`。档案失败也能产生事件 5，另查连接 phase。 |
| 6 DISCONNECTED / 7 PROFILE_LOADED | 已断开、已加载档案。主动断开与异常失联可结合 `error` 区分。 |
| 8 R_COMPLETE / 9 CALIBRATION_COMPLETE / 10 CALIBRATION_FAILED | R 模式完成、完整引导标定完成、标定失败。结合 `operation_sequence`、标定 result 和 error。 |
| 11 STREAM_PAUSED / 12 STREAM_COMMAND_FAILED | 停流命令已写入、显式流控写入失败。 |

## 串口与原始接收

`hex_glove_get_last_open_error` 返回 1 表示成功读取记录，`stage` 才标识失败环节。双有线同时记录 `hand`，其中 -1 表示没有可单独归因的端口，0 为左路，1 为右路。若传入空句柄或在进入启动流程前已因空指针返回，无法指望得到本次的新阶段记录。

| stage | 失败位置 | 下一步 |
| --- | --- | --- |
| 0 | 未记录打开失败 | 确认失败的函数和句柄。数据中断时改查接收统计。 |
| 1 | 端口名、双口组合或外部 I/O 回调无效 | 检查端口非空且左右互异，回调已初始化，双路确实对应两个通道。 |
| 2 | 操作系统未能打开端口 | 按当前平台解读 `platform_code`。Windows 原始码 2/3 对应找不到文件/路径，5/32 对应拒绝访问/共享冲突；Linux 的 2/19 对应不存在/无此设备，1/13/16 对应权限或忙。 |
| 3 | 串口配置失败 | 检查串口类型、驱动及其支持的速率/设置。 |
| 4 | 发送开流命令、清空输入或写入 ID 请求失败 | 记录外部 I/O 的 write/flush 结果；成功打开无需等到硬件确认或 ID 回复。 |
| 5 | 未能启动接收线程 | 检查宿主线程资源、销毁顺序与并发调用。 |

`platform_code=0` 可表示没有原始系统码。某些空指针在进入打开流程之前就被拒绝，例如 `hex_glove_start(glove, NULL)` 返回 0，此时该句柄可能仍保留上一次的阶段。先确认本次参数有效。特别是 Android USB Host 或其他外部 I/O，应同时记录宿主 USB 打开、权限、read/write/flush 的结果。不要将 Windows 的数值用作 Linux errno 或反过来解释。

对同一 glove 间隔一段时间读取两次 `hex_glove_get_receive_diagnostics`，比较增量。会话创建以来的 `bytes` 不增加，先检查端口、接线与是否已开流。字节增加但 `frames` 或目标手 `rotations` 持续不增加，再检查端口是否选对、对端配置、包格式及链路质量。四个旋转计数依次为**左根、左末、右根、右末**。`checksum_mismatches` 是观测到的校验不匹配数，不能直接当成丢包数。读取 `hex_glove_get_raw_hand_frame=1` 仅表示成功复制结构，继续检查 `root_live/tip_live` 及各自时间与序号。

## external 快照错误

下表符号省略公共前缀 `HEX_EXTERNAL_`。这些码只属于 external 包装调用。例如同样为 6，external 表示尚无缓存，partner 表示更新失败。

| 码 | 名称 | 含义和下一步 |
| --- | --- | --- |
| 0 | OK | 当前包装操作成功。仍需检查快照有效位。 |
| 1 | INVALID_ARGUMENT | 参数无效。核对句柄、非空输出或路径、手掩码。 |
| 2 | BAD_STRUCT_SIZE | 例如快照输出大小与库不匹配。设置 `struct_size=sizeof(结构)` 并核对 ABI。 |
| 3 | PORT_OPEN_FAILED | external 打开接收器失败。向同一 glove 查询打开阶段和原始系统码。 |
| 4 | PROFILE_LOAD_FAILED | 读取或校验档案失败。检查路径、文件及可读性。 |
| 5 | UPDATE_FAILED | 底层 `hex_mocap_update` 失败。检查骨骼句柄、状态位与原始接收诊断。 |
| 6 | NO_CAPTURED_FRAME | 尚未产生缓存，或启动、档案加载、reset 后缓存已清空。按所选更新路径先成功捕获一次。 |
| 7 | NO_TRACKED_HAND | 建立角度零位时，所选手的 15 个所需角度节点未全部跟踪。逐节点查看 `pose[hand].tracked_mask`。 |
| 8 | ANGLE_CALIBRATION_FAILED | 已通过基本跟踪/新帧检查，但 Hub 或精确角度零位未能建立。检查姿态和模型，在伸直中立位重新采集。 |
| 9 | NO_FRESH_FRAME | 建立角度零位时，所选手在当前缓存中没有新帧。在同一轮拿到要求的所有手位后重试。普通空轮次本身无需报错。 |

角度零位成功后，当前缓存中被标定手的角度有效位会清除。继续更新并等到 `angle_valid_mask` 置位再输出。重复读取同一缓存，`update_index` 不变；即使 capture 次数增加，也要按手区分真实新帧。

## mocap 状态位和标定诊断

`hex_mocap_get_status` 和 `frame.mocap_status` 使用 `mocap_types.h` 的组合位。用按位与逐项检查。0 表示没有下列状态位，并不保证任何指定手本轮有新帧。

| 位值 | 名称 | 含义和下一步 |
| --- | --- | --- |
| 0x01 | STUB | 占位实现标志。若在交付库中见到，记录实际加载的库路径、版本及 ABI。 |
| 0x02 | NO_GLOVE | 无可用 glove/输入上下文，空 mocap 句柄也会返回此位。先查句柄和输入来源。 |
| 0x04 | NO_SYNC_FRAME | 当前没有可用的左右手输入（两手都不可用）。检查目标手的原始 root/tip 数据；不能仅凭该位判断某一轮是否有新帧。 |
| 0x08 | R_NOT_DONE | 有活跃手尚未完成所需 R，或会话处于等待 R 的初始状态。查目标手的 R 状态和输入。 |
| 0x10 | NOT_IMPLEMENTED | 头文件定义的未实现标志。记录版本与触发调用，核对该功能在交付库中的支持情况。 |

**R 与引导标定使用不同枚举。** `hex_mocap_start_r_capture` 的 `hand_mask` 取 1、2、3，采样时长为有限数，范围 0.05–10 秒（含两端）。双手时两手都需有可用输入。开始后持续更新。`HexMocapRCaptureInfo.state` 与 partner 的 `r_state` 为 0 空闲、1 采样、2 完成、3 失败、4 取消。进度接近 1 时可能还在等稳定样本，成功以状态 2 为准。

partner 的 `calibration_begin` 还要求所选手均在 `streaming_hand_mask` 中。`HexPartnerCalibrationStatus.result` 为 0 空闲、1 运行、2 成功、3 取消、4 错误。**同一个 3 在 R state 代表失败，在 partner 标定 result 代表取消。** FULL 模式依次根据每手 `step` 和 `prompt_utf8` 操作：0 空闲，1 等 R，2 屈伸活动范围，3 拇指偏转，4 指尖对指习惯，5 等环长输入，6 完成，7 引导流程已取消/终止。由 partner 取消时以 `result=3` 确认取消。

详细 R 诊断应在重试前读取。若新的 partner 请求在进入底层 R 前就被拒绝，或上一轮 R 正在采样而重复启动，返回的诊断可能仍属上一次尝试。记录 `attempt`、请求手和时间，先核对是否为本次。已有句柄可直接做只读查询：

```cpp
HexMocapRCaptureDiagnostic d{};
d.struct_size = sizeof(d);
d.version = 1;
if (hex_mocap_get_r_capture_diagnostic(mocap, &d) == 1) {
    // 保存 attempt, stage, reason, failed_hand, samples, inliers, span_ms, age_ms。
}
```

`stage` 表示环节：0 空闲，1 获取输入，2 采样，3 模型，4 中立姿态，5 处理流程，6 完成，7 取消。`failed_hand` 为 -1（未指向单侧）、0（左）或 1（右）。`reason` 的解释与处理如下。

| reason | 含义 | 下一步 |
| --- | --- | --- |
| 0 | 未记录失败 | 结合 R state 判断空闲、运行或完成。 |
| 1 / 2 / 3 | 参数不合法 / 没有输入 / 指定手不可用 | 查手掩码、时长、已更新的输入和两侧在线情况。 |
| 4 / 5 / 6 | 超时 / 无样本 / 有效样本不足 | 记录 `samples/inliers/span_ms`，确认两路传感器持续出数，再采集完整窗口。 |
| 7 / 8 / 9 | 姿态不稳 / 传感器布局改变 / 样本过旧 | 分别检查手是否移动、设备/布局是否切换、两组旋转包和 `age_ms` 是否持续更新。 |
| 10 / 11 / 12 / 13 | 模型不兼容 / 模型无效 / 模型准备失败 / 无法建立模型参考 | 核对模型、档案与左右手，记录失败手和 `model_reason`；重复出现时将诊断一并交给支持人员。 |
| 14 / 15 | 角度中立参考失败 / 处理流程失败 | 恢复要求的中立姿态。保留 `pipeline_failed_mask` 和模型/档案版本。 |
| 16 / 17 / 18 | 分配失败 / 正忙 / 已取消 | 分别检查内存资源、正在进行的标定、用户取消记录。 |
| 19 / 20 | 单指佩戴调整超限 / 当前平手姿态偏离档案允许范围 | 检查佩戴、手型与对应个人档案，按重戴流程恢复基准后再试。 |

**原生Q17 七步**使用 `hex_mocap_seven_step_get_state`，与 partner FULL 分开。`state` 为 0 空闲、1 运行、2 完成、3 取消、4 失败。`step` 为 1 平手/R、2 张手、3 握拳、4–7 依次食指至小指对指。每手 `hex_mocap_get_contact_endpoint_status` 的 `phase` 为 0 未采端点（前三步可正常出现）、1 准备、2 捏、3 换姿势、4 掐、5 端点就绪、6 校验中、7 失败、8 小指采用标准动作。`completed_mask` 的位值 1 表示捏端点已采、2 表示掐端点已采，M7 单掐时 2 即为该指采齐，M11 捏和掐均完成为 3。此处的位与左右手无关。[按型号校准](Q17.zh-CN.md)暂停时同时查看 `pending_mask` 和两端样本数，Q17 中保留已采端点继续用 `contact_retry`，确定要丢弃当前所选手该指已有端点重新采集时才用 `contact_recapture`。完整待满足条件和失败位见 随包 `mocap_contact.h`、`mocap_calib_types.h`，压缩分发包可按[库文件说明](library/README.zh-CN.md)解压头文件。

[运行客户自检工具](DEBUGGING.zh-CN.md) · [返回参数手册](EXTERNAL_API_PARAMETERS.zh-CN.md) · [查看接入流程](PARTNER_INTEGRATION.zh-CN.md)
