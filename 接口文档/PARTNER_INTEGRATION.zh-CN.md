# 自动连接、标定与档案

`hex_partner_api.h` 提供单接收器的端口选择、重连、状态、标定和档案管理。应用先创建空闲 glove 和对应的 mocap 句柄，可附带同组 external 快照句柄。用 `hex_partner_config_init` 初始化配置并按需填写 `preferred_port_utf8`、`profile_dir_utf8` 和重连选项，然后调用 `hex_partner_create`。

1. 应用提供同一主机单调时钟的毫秒值，调用 `hex_partner_connect` 后定时调用 `hex_partner_tick`。
2. 通过 `hex_partner_get_status`、`hex_partner_get_event` 和 `hex_partner_get_timing` 观察连接及数据流。按手检查 `fresh_hand_mask` 与 `last_fresh_ms`。底层打开失败可查看 `port_error_stage` 和 `platform_error_code`。Windows 的 `COM` 口、Linux 的设备文件权限和端口占用均由宿主处理。
3. 通过 `hex_partner_calibration_begin` 启动工作流，轮询 `hex_partner_get_calibration` 读取进度和结果。需要[按手套型号进行 Q17 七步校准](Q17.zh-CN.md)的应用可参考 [SDK 快照接入](EXTERNAL_INTEGRATION.zh-CN.md) 和 `hex_mocap_api.h` 中的 `hex_mocap_seven_step_begin_endpoints` 系列。
4. 使用 `hex_partner_profile_path` 查询当前自动选择的 `.hexprofile`。自动档案按连接端口绑定。移动接收器后，可显式加载已备份的匹配档案。档案加载后核对模型、左右手和实际佩戴。
5. 断开调用 `hex_partner_disconnect`。先释放 partner，再释放所借用的 external、mocap 和 glove。partner 管理期间通过 partner 接口控制连接和更新。

连接等待期间要区分 `phase`（连接阶段）、`operation_state`（最近事务结果）和 `fresh_hand_mask`（本轮新帧）。例如 `tick=1, phase=7` 表示本轮已处理完连接失败。先记录 `operation_error`、`port_error_stage` 和 `platform_error_code`，再决定是否重新连接。完整对照见[返回值与状态码速查](STATUS_CODES.zh-CN.md)，复现步骤见[客户自检与故障定位](DEBUGGING.zh-CN.md)。

保存与恢复的两个文件、回退顺序和失败结果见[校准档案、板载包与 Q17 点表](PROFILE_FILES.zh-CN.md)。

## 双有线串口

调用 `hex_partner_create_wired(glove, mocap, external, &config, left_port, right_port)` 创建工作流，再使用同样的 `connect`、`tick`、状态和档案接口。左、右端口必须不同，而且各自的设备应输出对应手的数据。双口档案以有序端口对命名。交换端口顺序会改变档案绑定。

应用直接管理连接时，使用 `hex_glove_start_wired`。两路都打开后 `hex_glove_get_wired_open_mask` 返回 `3`。位 `1` 表示左路，位 `2` 表示右路。任一端口启动失败时 SDK 结束这次两路连接。调用 `hex_glove_get_last_wired_open_error` 读取失败侧、打开阶段和系统错误码。已连接时一路掉线，直接接入应用仍可读取另一手的数据。使用 partner 自动重连时，工作流按已配置的端口对重连。

双有线的设备时间和帧号独立。读取 `HexExternalFrame` 时按手核对有效位和时间戳。接收器 ID、无线信道和接收器原始配对队列对应单接收器模式。需要按主机输出时间对齐两路，可使用显式启用的重采样接口。Android 应用通过 USB Host 管理两路设备时，使用 [双路外部 I/O](ANDROID_INTEGRATION.zh-CN.md)。

[工作流示例](../examples/partner_workflow/main.cpp) · [参数手册](EXTERNAL_API_PARAMETERS.zh-CN.md)
