# 状态码及业务状态字典

先在[逐接口参数手册](SDK_PARAMETERS.zh-CN.md)确认返回值类型，再按结构体字段查表。相同数值在不同字段中含义不同。例如，事件轮询的返回值 2 表示暂无新事件，连接阶段 phase=2 表示正在连接，R 采集 state=2 表示完成。只有标为位掩码的字段才能组合多个值。

| 读数 | 从哪里取得 | 应如何使用 |
| --- | --- | --- |
| 事件返回 0 / 1 / 2 | `hex_partner_get_event` | 0 调用失败；1 读取并推进事件游标；2 暂无更新，保留游标 |
| 连接进度和故障 | `hex_partner_get_status` | 先查 [phase](#HexPartnerPhase)，需要时查 [last_error](#HexPartnerError)、[最近操作](#HexPartnerOperationState)及串口故障阶段 |
| R 或七步标定 | 对应 get_state、get_info、get_diagnostic | 先看[七步状态](#seven)或 [R 状态](#HexMocapRCaptureState)，再查具体原因 |
| 压力更新 | `hex_pressure_connection_update` | 正数为帧数，0 为本轮没有帧，−1 为更新错误。另查[压力状态](#HexPressureConnectionState)与[错误码](#pressure-error) |
| 同步输出 | `hex_mocap_get_output_sync_frame` | 返回 1 可读取输出，再根据每手有效位及[原因](#HexMocapOutputSyncInvalidReason)决定是否使用 |
| 录制和回放 | `hex_recording_get_info`、`hex_replay_get_state` | 分别查看[录制和播放标志](#playback)，文件错误文本用 `hex_recording_get_last_error` |


<a id="booleans"></a>
## 布尔标志与硬件校准

| 字段 | 数值 | 含义 |
| --- | ---: | --- |
| valid | 0 / 1 | 数据无效 / 有效 |
| connected | 0 / 1 | 未连接 / 已连接 |
| completed | 0 / 1 | 采集未达完成条件 / 已完成 |
| all_sys_mag_ready | 0 / 1 | 系统与磁校准未全部就绪 / 已全部就绪 |
| sensor_sys / gyro / acc / mag | 0–3 | 每个传感器报告的校准等级，0 最低、3 最高。 |

<a id="pressure-error"></a>
## 压力连接 last_error

| 字段 | 数值 | 含义 |
| --- | ---: | --- |
| last_error | 0 | 无当前错误 |
| last_error | 1 | 打开端口失败 |
| last_error | 2 | 发现或探测超时 |
| last_error | 3 | 读取或数据流超时 |

<a id="seven"></a>
## 七步状态、步骤和端点掩码

| 字段 | 数值 | 含义 |
| --- | ---: | --- |
| state | 0 | 空闲 |
| state | 1 | 进行中 |
| state | 2 | 完成 |
| state | 3 | 已取消 |
| state | 4 | 失败 |
| step | 1 | 平手/R |
| step | 2 | 张手 |
| step | 3 | 握拳 |
| step | 4 | 食指对指 |
| step | 5 | 中指对指 |
| step | 6 | 无名指对指 |
| step | 7 | 小指对指 |
| 端点 completed_mask | 1 | 捏合端点已采 |
| 端点 completed_mask | 2 | 掐合端点已采 |
| 端点 completed_mask | 3 | 两类端点均已采 |

<a id="geometry"></a>
## 自动几何采集及拟合原因

| 字段 | 数值 | 含义 |
| --- | ---: | --- |
| state | 0 | 未激活 |
| state | 1 | 等待姿态标签 |
| state | 2 | 正在采集 |
| state | 3 | 阶段结束，另查 accepted_mask |
| state | 4 | 已跳过 |
| reason[hand] | 0 | 接受拟合 |
| reason[hand] | 1 | 数据无效 |
| reason[hand] | 2 | 缺少姿势 |
| reason[hand] | 3 | 姿势变化不足 |
| reason[hand] | 4 | 不稳定 |
| reason[hand] | 5 | 原模型已经对齐 |
| reason[hand] | 6 | 没有改善 |
| reason[hand] | 7 | 留出姿势的误差变差 |
| reason[hand] | 8 | 达到允许修正边界 |
| reason[hand] | 9 | 数值计算失败 |
| reason[hand] | 100 | 重复姿势 |
| reason[hand] | 101 | 缺少新鲜 M11 输入 |
| reason[hand] | 102 | 用户跳过 |
| reason[hand] | 103 | 事务被拒绝 |
| reason[hand] | 104 | 已有接触回放 |

<a id="port-stage"></a>
## 端口打开阶段与操作系统错误

| 字段 | 数值 | 含义 |
| --- | ---: | --- |
| port_error_stage | 0 | 未记录失败阶段 |
| port_error_stage | 1 | 端口参数或双口组合无效 |
| port_error_stage | 2 | 操作系统打开端口失败 |
| port_error_stage | 3 | 设置串口参数失败 |
| port_error_stage | 4 | 启动命令、清空输入或 ID 请求写入失败 |
| platform_error_code | 平台原值 | Windows 常见 2/3 为文件或路径不存在，5 为拒绝访问，32 为共享冲突。Linux 常见 2/19 为找不到文件或设备，1/13 为权限不足，16 为忙。 |

<a id="playback"></a>
## 录制和播放标志

| 字段 | 数值 | 含义 |
| --- | ---: | --- |
| closed | 0 / 1 | 尚未停止或文件未确认结束 / 已停止或文件具有有效结束标志 |
| failed | 0 / 1 | 无失败标志 / 录制失败 |
| playing | 0 / 1 | 暂停、停止或到结尾 / 正在播放 |
| ended | 0 / 1 | 尚未结束 / 已到结尾 |
| loop | 0 / 1 | 单次 / 循环 |

<a id="HexAngleJointType"></a>
## HexAngleJointType

定义见随包头文件。 [声明](library/include/hex_glove/hex_angles_api.h)

| 数值 | C 常量 | 中文含义 |
| ---: | --- | --- |
| 0 | `HEX_ANGLE_NONE` | 未指定 |
| 1 | `HEX_ANGLE_WRIST` | 手腕 |
| 2 | `HEX_ANGLE_THUMB_CMC` | 拇指腕掌关节 |
| 3 | `HEX_ANGLE_THUMB_MCP` | 拇指掌指关节 |
| 4 | `HEX_ANGLE_THUMB_IP` | 拇指指间关节 |
| 5 | `HEX_ANGLE_MCP` | 掌指关节 |
| 6 | `HEX_ANGLE_PIP` | 近端指间关节 |
| 7 | `HEX_ANGLE_DIP` | 远端指间关节 |
| 8 | `HEX_ANGLE_TIP` | 指尖 |

<a id="HEX_ANIMATION_AUTO"></a>
## HEX_ANIMATION_AUTO

定义见随包头文件。 [声明](library/include/hex_glove/hex_animation_api.h)

| 数值 | C 常量 | 中文含义 |
| ---: | --- | --- |
| 0 | `HEX_ANIMATION_AUTO` | 按扩展名判断 |
| 1 | `HEX_ANIMATION_UNITY_JSON` | Unity JSON |
| 2 | `HEX_ANIMATION_UNITY_CSV` | Unity CSV |
| 0 | `HEX_ANIMATION_LOCAL` | 局部空间 |
| 1 | `HEX_ANIMATION_WORLD` | 世界空间 |
| 2 | `HEX_ANIMATION_PALM_LOCAL` | 手掌局部空间 |

<a id="HexMocapArticulationFlags"></a>
## HexMocapArticulationFlags

定义见随包头文件。各位可组合，用按位与逐项检查。 [声明](library/include/hex_glove/hex_articulation_api.h)

| 数值 | C 常量 | 中文含义 |
| ---: | --- | --- |
| 1 | `HEX_ARTICULATION_CAPTURE_BYPASS` | 采集期间旁路 |
| 2 | `HEX_ARTICULATION_UNSUPPORTED` | 不支持当前条件 |
| 4 | `HEX_ARTICULATION_GUARDED` | 已触发保护限制 |

<a id="HEX_MOCAP_CALIBRATION_POLICY_LEARNED"></a>
## HEX_MOCAP_CALIBRATION_POLICY_LEARNED

定义见随包头文件。 [声明](library/include/hex_glove/hex_calibration_policy_api.h)

| 数值 | C 常量 | 中文含义 |
| ---: | --- | --- |
| 0 | `HEX_MOCAP_CALIBRATION_POLICY_LEARNED` | 使用学习得到的校准策略 |
| 1 | `HEX_MOCAP_CALIBRATION_POLICY_STABLE_REFERENCE` | 使用稳定参考策略 |

<a id="HexReceiverConnectionPhase"></a>
## HexReceiverConnectionPhase

HexPartnerStatus.receiver_phase。 [声明](library/include/hex_glove/hex_device_workflow_api.h)

| 数值 | C 常量 | 中文含义 |
| ---: | --- | --- |
| 0 | `HEX_RECEIVER_STOPPED` | 已停止 |
| 1 | `HEX_RECEIVER_SEARCHING` | 正在搜索 |
| 2 | `HEX_RECEIVER_PROBING` | 正在探测候选端口 |
| 3 | `HEX_RECEIVER_CONNECTED` | 已连接 |
| 4 | `HEX_RECEIVER_RETRY` | 准备重试 |
| 5 | `HEX_RECEIVER_FAILED` | 失败 |

<a id="HexGloveSourceIdResult"></a>
## HexGloveSourceIdResult

定义见随包头文件。 [声明](library/include/hex_glove/hex_glove_source_id.h)

| 数值 | C 常量 | 中文含义 |
| ---: | --- | --- |
| 1 | `HEX_GLOVE_SOURCE_ID_OK` | 已取得无线逻辑来源标识 |
| 0 | `HEX_GLOVE_SOURCE_ID_NOT_READY` | 尚未就绪 |
| -1 | `HEX_GLOVE_SOURCE_ID_INVALID_ARGUMENT` | 参数错误 |
| -2 | `HEX_GLOVE_SOURCE_ID_BUFFER_TOO_SMALL` | 输出缓冲区不足 |
| -3 | `HEX_GLOVE_SOURCE_ID_WIRED_UNSUPPORTED` | 双有线会话不支持该标识 |

<a id="HexPartnerPhase"></a>
## HexPartnerPhase

HexPartnerStatus.phase。 [声明](library/include/hex_glove/hex_partner_api.h)

| 数值 | C 常量 | 中文含义 |
| ---: | --- | --- |
| 0 | `HEX_PARTNER_STOPPED` | 已停止 |
| 1 | `HEX_PARTNER_SEARCHING` | 搜索端口 |
| 2 | `HEX_PARTNER_CONNECTING` | 正在连接 |
| 3 | `HEX_PARTNER_WAITING_DATA` | 已连接，等待数据 |
| 4 | `HEX_PARTNER_STREAMING` | 正在输出数据 |
| 5 | `HEX_PARTNER_DATA_INTERRUPTED` | 数据中断 |
| 6 | `HEX_PARTNER_RETRYING` | 等待重连 |
| 7 | `HEX_PARTNER_FAILED` | 连接失败 |
| 8 | `HEX_PARTNER_STREAM_PAUSED` | 主动暂停数据流 |

<a id="HexPartnerError"></a>
## HexPartnerError

HexPartnerStatus.last_error / operation_error、HexPartnerEvent.error。 [声明](library/include/hex_glove/hex_partner_api.h)

| 数值 | C 常量 | 中文含义 |
| ---: | --- | --- |
| 0 | `HEX_PARTNER_OK` | 无错误 |
| 1 | `HEX_PARTNER_INVALID_ARGUMENT` | 参数无效 |
| 2 | `HEX_PARTNER_BAD_STRUCT_SIZE` | 结构体大小不匹配 |
| 3 | `HEX_PARTNER_OPEN_FAILED` | 打开接收器失败 |
| 4 | `HEX_PARTNER_RECEIVER_LOST` | 接收器掉线 |
| 5 | `HEX_PARTNER_DATA_TIMEOUT` | 等待新数据超时 |
| 6 | `HEX_PARTNER_UPDATE_FAILED` | 更新数据失败 |
| 7 | `HEX_PARTNER_R_START_FAILED` | 未能启动 R 校准 |
| 8 | `HEX_PARTNER_R_FAILED` | R 校准失败 |
| 9 | `HEX_PARTNER_CALIBRATION_FAILED` | 校准流程失败 |
| 10 | `HEX_PARTNER_PROFILE_NOT_FOUND` | 找不到档案 |
| 11 | `HEX_PARTNER_PROFILE_SAVE_FAILED` | 写入档案失败 |
| 12 | `HEX_PARTNER_PROFILE_LOAD_FAILED` | 读取档案失败 |
| 13 | `HEX_PARTNER_NO_PORT_BINDING` | 当前端口没有档案绑定 |
| 14 | `HEX_PARTNER_NO_FRESH_FRAME` | 当前没有新帧 |
| 15 | `HEX_PARTNER_ENCODE_FAILED` | 编码失败 |
| 16 | `HEX_PARTNER_PORT_NOT_FOUND` | 找不到串口 |
| 17 | `HEX_PARTNER_PORT_ACCESS_DENIED` | 访问被拒或端口被占用 |
| 18 | `HEX_PARTNER_PORT_CONFIG_FAILED` | 串口配置失败 |
| 19 | `HEX_PARTNER_START_COMMAND_FAILED` | 启动设备时发送命令失败 |
| 20 | `HEX_PARTNER_STREAM_COMMAND_FAILED` | 发送开流或停流命令失败 |

<a id="HexPartnerEventKind"></a>
## HexPartnerEventKind

HexPartnerEvent.kind、HexPartnerStatus.last_event。 [声明](library/include/hex_glove/hex_partner_api.h)

| 数值 | C 常量 | 中文含义 |
| ---: | --- | --- |
| 0 | `HEX_PARTNER_EVENT_NONE` | 无事件 |
| 1 | `HEX_PARTNER_EVENT_CONNECTED` | 接收器已连接 |
| 2 | `HEX_PARTNER_EVENT_STREAM_STARTED` | 开始输出新帧 |
| 3 | `HEX_PARTNER_EVENT_DATA_INTERRUPTED` | 数据流中断 |
| 4 | `HEX_PARTNER_EVENT_RETRYING` | 进入重试 |
| 5 | `HEX_PARTNER_EVENT_FAILED` | 操作失败 |
| 6 | `HEX_PARTNER_EVENT_DISCONNECTED` | 已断开 |
| 7 | `HEX_PARTNER_EVENT_PROFILE_LOADED` | 档案已加载 |
| 8 | `HEX_PARTNER_EVENT_R_COMPLETE` | R 校准完成 |
| 9 | `HEX_PARTNER_EVENT_CALIBRATION_COMPLETE` | 整套校准完成 |
| 10 | `HEX_PARTNER_EVENT_CALIBRATION_FAILED` | 整套校准失败 |
| 11 | `HEX_PARTNER_EVENT_STREAM_PAUSED` | 已暂停数据流 |
| 12 | `HEX_PARTNER_EVENT_STREAM_COMMAND_FAILED` | 流控制命令失败 |

<a id="HexPartnerCalibrationMode"></a>
## HexPartnerCalibrationMode

定义见随包头文件。 [声明](library/include/hex_glove/hex_partner_api.h)

| 数值 | C 常量 | 中文含义 |
| ---: | --- | --- |
| 0 | `HEX_PARTNER_CALIBRATION_R` | R 零点校准 |
| 1 | `HEX_PARTNER_CALIBRATION_FULL` | 完整校准 |

<a id="HexPartnerCalibrationResult"></a>
## HexPartnerCalibrationResult

定义见随包头文件。 [声明](library/include/hex_glove/hex_partner_api.h)

| 数值 | C 常量 | 中文含义 |
| ---: | --- | --- |
| 0 | `HEX_PARTNER_CALIBRATION_IDLE` | 空闲 |
| 1 | `HEX_PARTNER_CALIBRATION_RUNNING` | 进行中 |
| 2 | `HEX_PARTNER_CALIBRATION_SUCCEEDED` | 成功 |
| 3 | `HEX_PARTNER_CALIBRATION_CANCELLED` | 已取消 |
| 4 | `HEX_PARTNER_CALIBRATION_ERROR` | 失败 |

<a id="HexPartnerOperationKind"></a>
## HexPartnerOperationKind

HexPartnerStatus.operation_kind。 [声明](library/include/hex_glove/hex_partner_api.h)

| 数值 | C 常量 | 中文含义 |
| ---: | --- | --- |
| 0 | `HEX_PARTNER_OP_NONE` | 无操作 |
| 1 | `HEX_PARTNER_OP_CONNECT` | 连接 |
| 2 | `HEX_PARTNER_OP_DISCONNECT` | 断开 |
| 3 | `HEX_PARTNER_OP_CALIBRATE` | 校准 |
| 4 | `HEX_PARTNER_OP_PROFILE_LOAD` | 加载档案 |
| 5 | `HEX_PARTNER_OP_PROFILE_SAVE` | 保存档案 |
| 6 | `HEX_PARTNER_OP_STREAM_START` | 开流 |
| 7 | `HEX_PARTNER_OP_STREAM_STOP` | 停流 |

<a id="HexPartnerOperationState"></a>
## HexPartnerOperationState

HexPartnerStatus.operation_state。 [声明](library/include/hex_glove/hex_partner_api.h)

| 数值 | C 常量 | 中文含义 |
| ---: | --- | --- |
| 0 | `HEX_PARTNER_OP_IDLE` | 空闲 |
| 1 | `HEX_PARTNER_OP_RUNNING` | 运行中 |
| 2 | `HEX_PARTNER_OP_SUCCEEDED` | 已成功 |
| 3 | `HEX_PARTNER_OP_FAILED` | 已失败，查 operation_error |
| 4 | `HEX_PARTNER_OP_CANCELLED` | 已取消 |

<a id="HexMocapPipelineStage"></a>
## HexMocapPipelineStage

HexMocapPipelineState.applied_mask / failed_mask。各位可组合，用按位与逐项检查。 [声明](library/include/hex_glove/hex_pipeline_api.h)

| 数值 | C 常量 | 中文含义 |
| ---: | --- | --- |
| 1 | `HEX_PIPELINE_MODEL_DRIVER` | 模型驱动 |
| 2 | `HEX_PIPELINE_FOURSTEP` | 四步修正 |
| 4 | `HEX_PIPELINE_CCD` | CCD 解算 |
| 8 | `HEX_PIPELINE_PRECISE_ANGLES` | 精确角度 |
| 16 | `HEX_PIPELINE_RUNTIME_OFFSETS` | 运行时偏移 |
| 32 | `HEX_PIPELINE_CONTACT_REPLAY` | 接触回放 |
| 64 | `HEX_PIPELINE_SELF_COLLISION` | 防穿模 |
| 128 | `HEX_PIPELINE_DISPLAY_FILTER` | 显示滤波 |
| 256 | `HEX_PIPELINE_ARTICULATION` | 关节联动 |

<a id="HexPressureConnectionState"></a>
## HexPressureConnectionState

HexPressureConnectionStatus.state。 [声明](library/include/hex_glove/hex_pressure_connection_api.h)

| 数值 | C 常量 | 中文含义 |
| ---: | --- | --- |
| 0 | `HEX_PRESSURE_DISCONNECTED` | 未连接 |
| 1 | `HEX_PRESSURE_DISCOVERING` | 正在发现设备 |
| 2 | `HEX_PRESSURE_PROBING` | 正在探测端口 |
| 3 | `HEX_PRESSURE_CONNECTED` | 已连接 |
| 4 | `HEX_PRESSURE_RECONNECTING` | 等待重新连接 |
| 5 | `HEX_PRESSURE_FAULTED` | 故障 |

<a id="HEX_RECORDING_FRAME_VERSION"></a>
## HEX_RECORDING_FRAME_VERSION

定义见随包头文件。 [声明](library/include/hex_glove/hex_recording_api.h)

| 数值 | C 常量 | 中文含义 |
| ---: | --- | --- |
| 1 | `HEX_RECORDING_FRAME_VERSION` | 录制帧结构版本（独立常量） |
| 1 | `HEX_RECORDING_LEFT_DISPLAY` | 左手显示旋转有效 |
| 2 | `HEX_RECORDING_RIGHT_DISPLAY` | 右手显示旋转有效 |
| 4 | `HEX_RECORDING_LEFT_FK` | 左手正向运动学位置有效 |
| 8 | `HEX_RECORDING_RIGHT_FK` | 右手正向运动学位置有效 |

<a id="HEX_BROADCAST_UNITY_QUATERNION_JSON"></a>
## HEX_BROADCAST_UNITY_QUATERNION_JSON

定义见随包头文件。 [声明](library/include/hex_glove/hex_recording_api.h)

| 数值 | C 常量 | 中文含义 |
| ---: | --- | --- |
| 1 | `HEX_BROADCAST_UNITY_QUATERNION_JSON` | Unity 四元数 JSON |
| 2 | `HEX_BROADCAST_UNITY_POSITION_JSON` | Unity 位置 JSON |
| 3 | `HEX_BROADCAST_UNITY_POSE_JSON` | Unity 姿态 JSON |
| 4 | `HEX_BROADCAST_SDK_ANGLES_JSON` | SDK 角度 JSON |
| 5 | `HEX_BROADCAST_UNITY_PRESSURE_JSON` | 压力 JSON（此格式需压力帧编码器） |
| 6 | `HEX_BROADCAST_UNITY_PRECISE_ANGLES_JSON` | Unity 精确角度 JSON（使用专用角度编码器） |

<a id="HexLayoutMode"></a>
## HexLayoutMode

定义见随包头文件。 [声明](library/include/hex_glove/hex_runtime_api.h)

| 数值 | C 常量 | 中文含义 |
| ---: | --- | --- |
| 0 | `HEX_LAYOUT_AUTO` | 自动判断 |
| 1 | `HEX_LAYOUT_FORCE_11` | 强制 11 传感器 |
| 2 | `HEX_LAYOUT_FORCE_7` | 强制 7 传感器 |
| 3 | `HEX_LAYOUT_LOCK_11` | 锁定 11 传感器 |
| 4 | `HEX_LAYOUT_LOCK_7` | 锁定 7 传感器 |

<a id="HexMocapSelfCollisionFlags"></a>
## HexMocapSelfCollisionFlags

定义见随包头文件。各位可组合，用按位与逐项检查。 [声明](library/include/hex_glove/hex_self_collision_api.h)

| 数值 | C 常量 | 中文含义 |
| ---: | --- | --- |
| 1 | `HEX_SELF_COLLISION_ACTIVE` | 防穿模已激活 |
| 2 | `HEX_SELF_COLLISION_CORRECTED` | 已修正姿态 |
| 4 | `HEX_SELF_COLLISION_UNRESOLVED` | 仍有接触未解开 |
| 8 | `HEX_SELF_COLLISION_SWEEP_LIMIT` | 达到扫描限制 |
| 16 | `HEX_SELF_COLLISION_CAPTURE_BYPASS` | 采集期间旁路 |
| 32 | `HEX_SELF_COLLISION_MOTION_RESPONSE` | 已应用运动响应 |
| 64 | `HEX_SELF_COLLISION_RESTING` | 处于静止接触 |
| 128 | `HEX_SELF_COLLISION_HISTORY_REPAIRED` | 已修复历史状态 |

<a id="HexMocapCalibFlags"></a>
## HexMocapCalibFlags

定义见随包头文件。各位可组合，用按位与逐项检查。 [声明](library/include/hex_glove/mocap_calib_types.h)

| 数值 | C 常量 | 中文含义 |
| ---: | --- | --- |
| 1 | `HEX_MOCAP_CALIB_HAS_R` | 已有 R 参考 |
| 2 | `HEX_MOCAP_CALIB_HAS_ROM` | MCP 和 DIP 活动范围均就绪 |
| 4 | `HEX_MOCAP_CALIB_HAS_RING` | 已有指环标定 |
| 8 | `HEX_MOCAP_CALIB_HAS_TIP` | 已有指尖标定 |
| 16 | `HEX_MOCAP_CALIB_HAS_MCP_ROM` | 已有 MCP 活动范围 |
| 32 | `HEX_MOCAP_CALIB_HAS_DIP_ROM` | 已有 DIP 活动范围 |

<a id="HexMocapSevenStepFailure"></a>
## HexMocapSevenStepFailure

HexMocapSevenStepState.pending_mask 的高位。各位可组合，用按位与逐项检查。 [声明](library/include/hex_glove/mocap_calib_types.h)

| 数值 | C 常量 | 中文含义 |
| ---: | --- | --- |
| 65536 | `HEX_MOCAP_SEVEN_NO_POSE` | 未检测到所需姿态 |
| 131072 | `HEX_MOCAP_SEVEN_NOT_CLOSED` | 手势未闭合 |
| 262144 | `HEX_MOCAP_SEVEN_CONFLICTING_POSE` | 检测到冲突姿态 |
| 16777216 | `HEX_MOCAP_SEVEN_FAILED_LEFT` | 左手失败 |
| 33554432 | `HEX_MOCAP_SEVEN_FAILED_RIGHT` | 右手失败 |

<a id="HexMocapTipContactStyle"></a>
## HexMocapTipContactStyle

定义见随包头文件。 [声明](library/include/hex_glove/mocap_calib_types.h)

| 数值 | C 常量 | 中文含义 |
| ---: | --- | --- |
| 0 | `HEX_MOCAP_TIP_ELONGATED` | 延展型 |
| 1 | `HEX_MOCAP_TIP_TIGHT_CIRCLE` | 紧圆型 |
| 2 | `HEX_MOCAP_TIP_SMOOTH_ARC` | 平滑弧型 |
| 3 | `HEX_MOCAP_TIP_DIP_LED` | DIP 主导 |
| 4 | `HEX_MOCAP_TIP_MCP_LED` | MCP 主导 |
| 5 | `HEX_MOCAP_TIP_BALANCED` | 平衡型 |

<a id="HexMocapContactGateMode"></a>
## HexMocapContactGateMode

定义见随包头文件。 [声明](library/include/hex_glove/mocap_contact.h)

| 数值 | C 常量 | 中文含义 |
| ---: | --- | --- |
| 0 | `HEX_MOCAP_CONTACT_CURRENT_UNITY` | 与当前 Unity 接触判定一致 |
| 1 | `HEX_MOCAP_CONTACT_NORMALIZED_EXPERIMENTAL` | 归一化实验判定 |

<a id="HexMocapContactCalibFlags"></a>
## HexMocapContactCalibFlags

定义见随包头文件。各位可组合，用按位与逐项检查。 [声明](library/include/hex_glove/mocap_contact.h)

| 数值 | C 常量 | 中文含义 |
| ---: | --- | --- |
| 1 | `HEX_MOCAP_CONTACT_HAS_RANGE` | 已有接触范围 |
| 2 | `HEX_MOCAP_CONTACT_HAS_MCP_EXTRA` | 已有 MCP 附加修正 |
| 4 | `HEX_MOCAP_CONTACT_HAS_THUMB_EXTRA` | 已有拇指附加修正 |

<a id="HexMocapContactCapturePreset"></a>
## HexMocapContactCapturePreset

定义见随包头文件。 [声明](library/include/hex_glove/mocap_contact.h)

| 数值 | C 常量 | 中文含义 |
| ---: | --- | --- |
| 0 | `HEX_MOCAP_CAPTURE_LEGACY_CANDIDATE` | 旧候选预设 |
| 1 | `HEX_MOCAP_CAPTURE_CURRENT_UNITY` | 当前 Unity 预设 |

<a id="HexMocapContactCapturePending"></a>
## HexMocapContactCapturePending

七步及端点的 pending_mask。各位可组合，用按位与逐项检查。 [声明](library/include/hex_glove/mocap_contact.h)

| 数值 | C 常量 | 中文含义 |
| ---: | --- | --- |
| 1 | `HEX_MOCAP_CAPTURE_NOT_ACTIVE` | 当前未采集 |
| 2 | `HEX_MOCAP_CAPTURE_PREPARING` | 准备阶段 |
| 4 | `HEX_MOCAP_CAPTURE_NEEDS_TOTAL` | 总样本不足 |
| 8 | `HEX_MOCAP_CAPTURE_NEEDS_CLOSE` | 闭合样本不足 |
| 16 | `HEX_MOCAP_CAPTURE_NEEDS_FLEX` | 弯曲跨度不足 |
| 32 | `HEX_MOCAP_CAPTURE_NEEDS_RATIO` | 有效样本比例不足 |
| 64 | `HEX_MOCAP_CAPTURE_NEEDS_TRAJECTORY` | 轨迹覆盖不足 |
| 128 | `HEX_MOCAP_CAPTURE_NEEDS_DISTAL` | 远端关节证据不足 |
| 256 | `HEX_MOCAP_CAPTURE_NEEDS_VERIFICATION` | 等待验证 |
| 512 | `HEX_MOCAP_CAPTURE_NEEDS_NATURAL_POSE` | 等待自然姿态 |
| 1024 | `HEX_MOCAP_CAPTURE_NEEDS_RETURN` | 等待手指回位 |
| 2048 | `HEX_MOCAP_CAPTURE_TIMED_OUT` | 采样超时 |
| 4096 | `HEX_MOCAP_CAPTURE_REPLAY_VALIDATING` | 正在回放验证 |
| 8192 | `HEX_MOCAP_CAPTURE_LITTLE_STANDARD` | 小指采用标准动作 |
| 16384 | `HEX_MOCAP_CAPTURE_WAIT_PARTNER` | 等待另一只手 |

<a id="HexMocapContactEndpointPhase"></a>
## HexMocapContactEndpointPhase

HexMocapContactEndpointStatus.phase。 [声明](library/include/hex_glove/mocap_contact.h)

| 数值 | C 常量 | 中文含义 |
| ---: | --- | --- |
| 0 | `HEX_MOCAP_ENDPOINT_INACTIVE` | 未采集 |
| 1 | `HEX_MOCAP_ENDPOINT_PREPARING` | 准备 |
| 2 | `HEX_MOCAP_ENDPOINT_PINCH` | 捏合采集 |
| 3 | `HEX_MOCAP_ENDPOINT_CHANGE` | 切换姿势 |
| 4 | `HEX_MOCAP_ENDPOINT_CLAW` | 掐合采集 |
| 5 | `HEX_MOCAP_ENDPOINT_READY` | 端点就绪 |
| 6 | `HEX_MOCAP_ENDPOINT_VALIDATING` | 正在验证 |
| 7 | `HEX_MOCAP_ENDPOINT_FAILED` | 采集失败 |
| 8 | `HEX_MOCAP_ENDPOINT_LITTLE_STANDARD` | 小指采用标准动作 |

<a id="HexMocapHandDriverFlags"></a>
## HexMocapHandDriverFlags

定义见随包头文件。各位可组合，用按位与逐项检查。 [声明](library/include/hex_glove/mocap_driver.h)

| 数值 | C 常量 | 中文含义 |
| ---: | --- | --- |
| 1 | `HEX_MOCAP_HAND_PRESENT` | 检测到手 |
| 2 | `HEX_MOCAP_HAND_INPUT_VALID` | 输入有效 |
| 4 | `HEX_MOCAP_HAND_HAS_R` | 已有 R 参考 |
| 8 | `HEX_MOCAP_HAND_R_SAMPLING` | R 正在采样 |
| 16 | `HEX_MOCAP_HAND_M7_REAL_INPUT` | 使用 M7 实际输入 |
| 32 | `HEX_MOCAP_HAND_LAYOUT_CHANGED` | 输入布局已变化 |

<a id="HexMocapRCaptureState"></a>
## HexMocapRCaptureState

HexMocapRCaptureInfo.state。 [声明](library/include/hex_glove/mocap_driver.h)

| 数值 | C 常量 | 中文含义 |
| ---: | --- | --- |
| 0 | `HEX_MOCAP_R_IDLE` | 空闲 |
| 1 | `HEX_MOCAP_R_SAMPLING` | 采集 R 参考中 |
| 2 | `HEX_MOCAP_R_COMPLETE` | 采集完成，已提交所选手 |
| 3 | `HEX_MOCAP_R_FAILED` | 本次采集失败 |
| 4 | `HEX_MOCAP_R_CANCELLED` | 本次采集已取消 |

<a id="HexMocapQuickRMode"></a>
## HexMocapQuickRMode

定义见随包头文件。 [声明](library/include/hex_glove/mocap_driver.h)

| 数值 | C 常量 | 中文含义 |
| ---: | --- | --- |
| 0 | `HEX_QUICK_R_AUTO` | 自动保护已有训练的手 |
| 1 | `HEX_QUICK_R_ENROLL` | 注册新佩戴参考 |
| 2 | `HEX_QUICK_R_REQUIRE_PROFILE` | 要求所选手已有档案零点 |

<a id="HexMocapQuickRPoseState"></a>
## HexMocapQuickRPoseState

定义见随包头文件。 [声明](library/include/hex_glove/mocap_driver.h)

| 数值 | C 常量 | 中文含义 |
| ---: | --- | --- |
| 0 | `HEX_QUICK_R_WAITING` | 等待有效姿态 |
| 1 | `HEX_QUICK_R_READY` | 姿态就绪 |
| 2 | `HEX_QUICK_R_STRAIGHTEN` | 需要伸直并保持稳定 |
| 3 | `HEX_QUICK_R_MISSING` | 所选手缺少 R |
| 4 | `HEX_QUICK_R_DRIFT` | 检测到漂移，需要重做 R |

<a id="HexMocapRDiagnosticStage"></a>
## HexMocapRDiagnosticStage

HexMocapRCaptureDiagnostic.stage。 [声明](library/include/hex_glove/mocap_driver.h)

| 数值 | C 常量 | 中文含义 |
| ---: | --- | --- |
| 0 | `HEX_MOCAP_R_STAGE_IDLE` | 空闲 |
| 1 | `HEX_MOCAP_R_STAGE_ACQUIRE` | 获取采样输入 |
| 2 | `HEX_MOCAP_R_STAGE_SAMPLE` | 采集样本 |
| 3 | `HEX_MOCAP_R_STAGE_MODEL` | 准备模型 |
| 4 | `HEX_MOCAP_R_STAGE_NEUTRAL` | 建立中立姿态 |
| 5 | `HEX_MOCAP_R_STAGE_PIPELINE` | 更新解算流程 |
| 6 | `HEX_MOCAP_R_STAGE_COMPLETE` | 完成 |
| 7 | `HEX_MOCAP_R_STAGE_CANCELLED` | 取消 |

<a id="HexMocapRDiagnosticReason"></a>
## HexMocapRDiagnosticReason

HexMocapRCaptureDiagnostic.reason。 [声明](library/include/hex_glove/mocap_driver.h)

| 数值 | C 常量 | 中文含义 |
| ---: | --- | --- |
| 0 | `HEX_MOCAP_R_REASON_NONE` | 无故障原因 |
| 1 | `HEX_MOCAP_R_REASON_INVALID_REQUEST` | 请求参数无效 |
| 2 | `HEX_MOCAP_R_REASON_NO_INPUT` | 没有输入 |
| 3 | `HEX_MOCAP_R_REASON_HAND_UNAVAILABLE` | 所选手不可用 |
| 4 | `HEX_MOCAP_R_REASON_TIMEOUT` | 超时 |
| 5 | `HEX_MOCAP_R_REASON_EMPTY` | 没有样本 |
| 6 | `HEX_MOCAP_R_REASON_INSUFFICIENT` | 样本不足 |
| 7 | `HEX_MOCAP_R_REASON_UNSTABLE` | 采样不稳定 |
| 8 | `HEX_MOCAP_R_REASON_LAYOUT_CHANGED` | 输入布局发生变化 |
| 9 | `HEX_MOCAP_R_REASON_STALE` | 输入过期 |
| 10 | `HEX_MOCAP_R_REASON_MODEL_INCOMPATIBLE` | 模型不兼容 |
| 11 | `HEX_MOCAP_R_REASON_MODEL_INVALID` | 模型无效 |
| 12 | `HEX_MOCAP_R_REASON_MODEL_PREPARATION` | 模型准备失败 |
| 13 | `HEX_MOCAP_R_REASON_MODEL_REFERENCE` | 模型参考无效 |
| 14 | `HEX_MOCAP_R_REASON_ANGLE_NEUTRAL` | 角度零位不可用 |
| 15 | `HEX_MOCAP_R_REASON_PIPELINE` | 解算流程失败 |
| 16 | `HEX_MOCAP_R_REASON_ALLOCATION` | 分配内存失败 |
| 17 | `HEX_MOCAP_R_REASON_BUSY` | 已有采集任务 |
| 18 | `HEX_MOCAP_R_REASON_CANCELLED` | 用户取消 |
| 19 | `HEX_MOCAP_R_REASON_FINGER_ADJUSTMENT_LIMIT` | 手指修正量超过限制 |
| 20 | `HEX_MOCAP_R_REASON_PROFILE_FLAT_LIMIT` | 档案平手参考偏差超过限制 |

<a id="HexMocapOutputSyncTimeDomain"></a>
## HexMocapOutputSyncTimeDomain

定义见随包头文件。 [声明](library/include/hex_glove/mocap_output_sync.h)

| 数值 | C 常量 | 中文含义 |
| ---: | --- | --- |
| 1 | `HEX_MOCAP_OUTPUT_HOST_SOLVE` | 主机解算时钟 |
| 2 | `HEX_MOCAP_OUTPUT_OFFLINE_CALLER` | 离线调用者时钟 |

<a id="HexMocapOutputSyncInvalidReason"></a>
## HexMocapOutputSyncInvalidReason

同步帧的各手 invalid_reason。 [声明](library/include/hex_glove/mocap_output_sync.h)

| 数值 | C 常量 | 中文含义 |
| ---: | --- | --- |
| 0 | `HEX_MOCAP_OUTPUT_VALID` | 有效 |
| 1 | `HEX_MOCAP_OUTPUT_WARMUP` | 历史还在预热 |
| 2 | `HEX_MOCAP_OUTPUT_NO_BEFORE` | 缺少目标时刻之前的样本 |
| 3 | `HEX_MOCAP_OUTPUT_NO_AFTER` | 缺少目标时刻之后的样本 |
| 4 | `HEX_MOCAP_OUTPUT_GAP` | 插值间隔过大 |
| 5 | `HEX_MOCAP_OUTPUT_STALE` | 样本过期 |
| 6 | `HEX_MOCAP_OUTPUT_NOT_TRACKED` | 目标手未跟踪 |
| 7 | `HEX_MOCAP_OUTPUT_GEOMETRY` | 姿态几何无效 |

<a id="HexMocapHandSide"></a>
## HexMocapHandSide

定义见随包头文件。 [声明](library/include/hex_glove/mocap_types.h)

| 数值 | C 常量 | 中文含义 |
| ---: | --- | --- |
| 0 | `HEX_MOCAP_HAND_LEFT` | 左手 |
| 1 | `HEX_MOCAP_HAND_RIGHT` | 右手 |

<a id="HexMocapHandMask"></a>
## HexMocapHandMask

定义见随包头文件。各位可组合，用按位与逐项检查。 [声明](library/include/hex_glove/mocap_types.h)

| 数值 | C 常量 | 中文含义 |
| ---: | --- | --- |
| 0 | `HEX_MOCAP_MASK_NONE` | 没有手 |
| 1 | `HEX_MOCAP_MASK_LEFT` | 左手 |
| 2 | `HEX_MOCAP_MASK_RIGHT` | 右手 |
| 3 | `HEX_MOCAP_MASK_BOTH` | 双手 |

<a id="HexMocapStatusFlags"></a>
## HexMocapStatusFlags

定义见随包头文件。各位可组合，用按位与逐项检查。 [声明](library/include/hex_glove/mocap_types.h)

| 数值 | C 常量 | 中文含义 |
| ---: | --- | --- |
| 0 | `HEX_MOCAP_STATUS_OK` | 正常 |
| 1 | `HEX_MOCAP_STATUS_STUB` | 占位解算标志 |
| 2 | `HEX_MOCAP_STATUS_NO_GLOVE` | 没有手套输入 |
| 4 | `HEX_MOCAP_STATUS_NO_SYNC_FRAME` | 没有同步帧 |
| 8 | `HEX_MOCAP_STATUS_R_NOT_DONE` | 尚未完成 R 校准 |
| 16 | `HEX_MOCAP_STATUS_NOT_IMPLEMENTED` | 当前路径未实现 |

<a id="HexGloveImuLayout"></a>
## HexGloveImuLayout

定义见随包头文件。 [声明](library/include/hex_glove/types.h)

| 数值 | C 常量 | 中文含义 |
| ---: | --- | --- |
| 0 | `HEX_GLOVE_LAYOUT_UNKNOWN` | 布局未知 |
| 7 | `HEX_GLOVE_LAYOUT_SEVEN` | 7 传感器 |
| 11 | `HEX_GLOVE_LAYOUT_ELEVEN` | 11 传感器 |

<a id="HexGloveProductLine"></a>
## HexGloveProductLine

定义见随包头文件。 [声明](library/include/hex_glove/types.h)

| 数值 | C 常量 | 中文含义 |
| ---: | --- | --- |
| 0 | `HEX_GLOVE_PRODUCT_UNKNOWN` | 产品未知 |
| 7 | `HEX_GLOVE_PRODUCT_M7` | M7 |
| 11 | `HEX_GLOVE_PRODUCT_M11` | M11 |
