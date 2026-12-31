# 125 项公开接口返回值速查

按功能查阅。点击函数名可查看每个参数、状态字段和调用条件。

## 关节角度

| 接口 | 原始返回值 |
| --- | --- |
| [hex_angle_hub_calibrate](SDK_PARAMETERS.zh-CN.md#hex_angle_hub_calibrate) | 1 表示操作成功，0 表示操作失败。 |
| [hex_angle_hub_config_init](SDK_PARAMETERS.zh-CN.md#hex_angle_hub_config_init) | 1 表示操作成功，0 表示操作失败。 |
| [hex_angle_hub_state_init](SDK_PARAMETERS.zh-CN.md#hex_angle_hub_state_init) | 1 表示操作成功，0 表示操作失败。 |
| [hex_angle_hub_update](SDK_PARAMETERS.zh-CN.md#hex_angle_hub_update) | 1 表示操作成功，0 表示操作失败。 |

## 动画导入、播放与导出

| 接口 | 原始返回值 |
| --- | --- |
| [hex_animation_close](SDK_PARAMETERS.zh-CN.md#hex_animation_close) | void，无返回值。 |
| [hex_animation_export_bvh](SDK_PARAMETERS.zh-CN.md#hex_animation_export_bvh) | 1 表示操作成功，0 表示操作失败。 |
| [hex_animation_export_csv](SDK_PARAMETERS.zh-CN.md#hex_animation_export_csv) | 1 表示操作成功，0 表示操作失败。 |
| [hex_animation_export_fbx](SDK_PARAMETERS.zh-CN.md#hex_animation_export_fbx) | 1 表示操作成功，0 表示操作失败。 |
| [hex_animation_export_json](SDK_PARAMETERS.zh-CN.md#hex_animation_export_json) | 1 表示操作成功，0 表示操作失败。 |
| [hex_animation_from_recording](SDK_PARAMETERS.zh-CN.md#hex_animation_from_recording) | 非空为新句柄。NULL 表示未创建，检查传入配置、资源或文件。成功后须释放句柄。 |
| [hex_animation_get_display_pose](SDK_PARAMETERS.zh-CN.md#hex_animation_get_display_pose) | 1 表示操作成功，0 表示操作失败。调用失败时不要使用本次输出。 |
| [hex_animation_get_info](SDK_PARAMETERS.zh-CN.md#hex_animation_get_info) | 1 表示操作成功，0 表示操作失败。调用失败时不要使用本次输出。 |
| [hex_animation_get_state](SDK_PARAMETERS.zh-CN.md#hex_animation_get_state) | 1 表示操作成功，0 表示操作失败。调用失败时不要使用本次输出。 |
| [hex_animation_open](SDK_PARAMETERS.zh-CN.md#hex_animation_open) | 非空为新句柄。NULL 表示未创建，检查传入配置、资源或文件。成功后须释放句柄。 |
| [hex_animation_pause](SDK_PARAMETERS.zh-CN.md#hex_animation_pause) | 1 表示操作成功，0 表示操作失败。 |
| [hex_animation_play](SDK_PARAMETERS.zh-CN.md#hex_animation_play) | 1 表示操作成功，0 表示操作失败。 |
| [hex_animation_seek_time](SDK_PARAMETERS.zh-CN.md#hex_animation_seek_time) | 1 表示操作成功，0 表示操作失败。 |
| [hex_animation_set_speed](SDK_PARAMETERS.zh-CN.md#hex_animation_set_speed) | 1 表示操作成功，0 表示操作失败。 |
| [hex_animation_tick](SDK_PARAMETERS.zh-CN.md#hex_animation_tick) | 1 表示操作成功，0 表示操作失败。 |

## 关节联动

| 接口 | 原始返回值 |
| --- | --- |
| [hex_mocap_articulation_config_init](SDK_PARAMETERS.zh-CN.md#hex_mocap_articulation_config_init) | 1 表示操作成功，0 表示操作失败。 |
| [hex_mocap_get_articulation_config](SDK_PARAMETERS.zh-CN.md#hex_mocap_get_articulation_config) | 1 表示操作成功，0 表示操作失败。调用失败时不要使用本次输出。 |
| [hex_mocap_set_articulation_config](SDK_PARAMETERS.zh-CN.md#hex_mocap_set_articulation_config) | 1 表示操作成功，0 表示操作失败。 |

## 校准策略

| 接口 | 原始返回值 |
| --- | --- |
| [hex_mocap_get_calibration_policy](SDK_PARAMETERS.zh-CN.md#hex_mocap_get_calibration_policy) | 1 表示操作成功，0 表示操作失败。调用失败时不要使用本次输出。 |
| [hex_mocap_set_calibration_policy](SDK_PARAMETERS.zh-CN.md#hex_mocap_set_calibration_policy) | 1 表示操作成功，0 表示操作失败。 |

## 接收器与硬件校准

| 接口 | 原始返回值 |
| --- | --- |
| [hex_glove_is_receiver_open](SDK_PARAMETERS.zh-CN.md#hex_glove_is_receiver_open) | 1 为真，0 为假。无效句柄也可能返回 0。 |
| [hex_hardware_calibration_init](SDK_PARAMETERS.zh-CN.md#hex_hardware_calibration_init) | 1 表示操作成功，0 表示操作失败。 |
| [hex_hardware_calibration_update](SDK_PARAMETERS.zh-CN.md#hex_hardware_calibration_update) | 1 已成功更新状态（含仍在等待）；0 状态版本、手掩码、传感器数或传入读数无效。完成条件看 completed。 |

## 原始手套与设备

| 接口 | 原始返回值 |
| --- | --- |
| [hex_glove_create](SDK_PARAMETERS.zh-CN.md#hex_glove_create) | 非空为新句柄。NULL 表示未创建，检查传入配置、资源或文件。成功后须释放句柄。 |
| [hex_glove_destroy](SDK_PARAMETERS.zh-CN.md#hex_glove_destroy) | void，无返回值。 |
| [hex_glove_get_device_snapshot](SDK_PARAMETERS.zh-CN.md#hex_glove_get_device_snapshot) | 1 已复制快照，未连接时也能读取。0 表示句柄或输出指针无效。 |
| [hex_glove_get_raw_hand_frame](SDK_PARAMETERS.zh-CN.md#hex_glove_get_raw_hand_frame) | 1 已复制快照，两路均无实时输入时也可返回 1。0 表示句柄、手侧、指针或结构大小无效。 |
| [hex_glove_get_receive_diagnostics](SDK_PARAMETERS.zh-CN.md#hex_glove_get_receive_diagnostics) | 1 已复制统计，即使尚未收包。0 表示句柄、指针或结构大小无效。 |
| [hex_glove_get_wired_open_mask](SDK_PARAMETERS.zh-CN.md#hex_glove_get_wired_open_mask) | 位掩码。1 左手，2 右手，3 双手，0 表示空集合。 |
| [hex_glove_send_get_route](SDK_PARAMETERS.zh-CN.md#hex_glove_send_get_route) | void，无返回值。 |

## 动捕、模型与校准

| 接口 | 原始返回值 |
| --- | --- |
| [hex_mocap_auto_geometry_skip](SDK_PARAMETERS.zh-CN.md#hex_mocap_auto_geometry_skip) | 1 表示操作成功，0 表示操作失败。 |
| [hex_mocap_cancel_r](SDK_PARAMETERS.zh-CN.md#hex_mocap_cancel_r) | 1 已处理。采集中取消会进入状态 4。0 句柄无效。 |
| [hex_mocap_contact_recapture](SDK_PARAMETERS.zh-CN.md#hex_mocap_contact_recapture) | 1 已重启当前手指采集。0 表示句柄无效、请求或当前输入不满足条件，未执行重采。 |
| [hex_mocap_create](SDK_PARAMETERS.zh-CN.md#hex_mocap_create) | 非空为新句柄。NULL 表示未创建，检查传入配置、资源或文件。成功后须释放句柄。 |
| [hex_mocap_destroy](SDK_PARAMETERS.zh-CN.md#hex_mocap_destroy) | void，无返回值。 |
| [hex_mocap_driver_config_init](SDK_PARAMETERS.zh-CN.md#hex_mocap_driver_config_init) | 1 表示操作成功，0 表示操作失败。 |
| [hex_mocap_get_auto_geometry_state](SDK_PARAMETERS.zh-CN.md#hex_mocap_get_auto_geometry_state) | 1 表示操作成功，0 表示操作失败。调用失败时不要使用本次输出。 |
| [hex_mocap_get_contact_endpoint_status](SDK_PARAMETERS.zh-CN.md#hex_mocap_get_contact_endpoint_status) | 1 已复制状态，前三个基础阶段也可返回 1 且 phase 为 0。0 表示句柄、手侧、指针、结构大小无效或该手不处于支持的端点模式。 |
| [hex_mocap_get_contact_quality](SDK_PARAMETERS.zh-CN.md#hex_mocap_get_contact_quality) | 1 表示操作成功，0 表示操作失败。调用失败时不要使用本次输出。 |
| [hex_mocap_get_contact_trajectory](SDK_PARAMETERS.zh-CN.md#hex_mocap_get_contact_trajectory) | 1 长度查询或复制成功；0 参数错误或数组不足。若仅容量不足，count 已写入所需样本数。 |
| [hex_mocap_get_display_pose](SDK_PARAMETERS.zh-CN.md#hex_mocap_get_display_pose) | 1 已取得姿态，可包含缓存或静止姿态。0 表示句柄、手侧、输出指针或结构大小无效，或模型不可用、求解失败。 |
| [hex_mocap_get_driver_config](SDK_PARAMETERS.zh-CN.md#hex_mocap_get_driver_config) | 1 表示操作成功，0 表示操作失败。调用失败时不要使用本次输出。 |
| [hex_mocap_get_hand_calib_results](SDK_PARAMETERS.zh-CN.md#hex_mocap_get_hand_calib_results) | 1 表示操作成功，0 表示操作失败。调用失败时不要使用本次输出。 |
| [hex_mocap_get_hand_driver_state](SDK_PARAMETERS.zh-CN.md#hex_mocap_get_hand_driver_state) | 1 表示操作成功，0 表示操作失败。调用失败时不要使用本次输出。 |
| [hex_mocap_get_hand_shape](SDK_PARAMETERS.zh-CN.md#hex_mocap_get_hand_shape) | 1 表示操作成功，0 表示操作失败。调用失败时不要使用本次输出。 |
| [hex_mocap_get_live_render_pose](SDK_PARAMETERS.zh-CN.md#hex_mocap_get_live_render_pose) | 1 已取得姿态，可包含缓存或静止姿态。0 表示句柄、手侧、输出指针或结构大小无效，或模型不可用、求解失败。 |
| [hex_mocap_get_personal_geometry](SDK_PARAMETERS.zh-CN.md#hex_mocap_get_personal_geometry) | 1 表示操作成功，0 表示操作失败。调用失败时不要使用本次输出。 |
| [hex_mocap_get_personal_geometry_status](SDK_PARAMETERS.zh-CN.md#hex_mocap_get_personal_geometry_status) | 1 表示操作成功，0 表示操作失败。调用失败时不要使用本次输出。 |
| [hex_mocap_get_pip_priority_config](SDK_PARAMETERS.zh-CN.md#hex_mocap_get_pip_priority_config) | 1 表示操作成功，0 表示操作失败。调用失败时不要使用本次输出。 |
| [hex_mocap_get_profile_r_changed_mask](SDK_PARAMETERS.zh-CN.md#hex_mocap_get_profile_r_changed_mask) | 1 左、2 右、3 双手。0 表示无变化、本轮未完成或句柄为空。先确认 `state=2`。 |
| [hex_mocap_get_profile_zero_mask](SDK_PARAMETERS.zh-CN.md#hex_mocap_get_profile_zero_mask) | 1 左、2 右、3 双手。0 表示没有档案零位或句柄为空。 |
| [hex_mocap_get_r_capture_diagnostic](SDK_PARAMETERS.zh-CN.md#hex_mocap_get_r_capture_diagnostic) | 1 读到诊断。0 句柄、输出指针、结构大小或版本无效。传入 `version=1`。 |
| [hex_mocap_get_r_capture_info](SDK_PARAMETERS.zh-CN.md#hex_mocap_get_r_capture_info) | 1 读取成功，0 句柄、指针或结构大小无效。仅 `state=2` 表示采集已提交。 |
| [hex_mocap_get_skeleton_definition](SDK_PARAMETERS.zh-CN.md#hex_mocap_get_skeleton_definition) | 1 表示操作成功，0 表示操作失败。调用失败时不要使用本次输出。 |
| [hex_mocap_profile_import](SDK_PARAMETERS.zh-CN.md#hex_mocap_profile_import) | 1 导入成功。0 表示句柄、缓冲区、长度、档案内容或当前状态等不满足要求。 |
| [hex_mocap_profile_points_json](SDK_PARAMETERS.zh-CN.md#hex_mocap_profile_points_json) | 1 长度查询或 JSON 写入成功；0 表示没有可导出的点表、参数无效、写入容量不足或生成失败。 |
| [hex_mocap_profile_save](SDK_PARAMETERS.zh-CN.md#hex_mocap_profile_save) | 1 两份文件均已写入。0 表示参数无效、采集尚未结束、文件已存在、编码或写入失败。此时仍可能已生成完整档案。 |
| [hex_mocap_set_driver_config](SDK_PARAMETERS.zh-CN.md#hex_mocap_set_driver_config) | 1 表示操作成功，0 表示操作失败。 |
| [hex_mocap_set_hand_shape](SDK_PARAMETERS.zh-CN.md#hex_mocap_set_hand_shape) | 1 表示操作成功，0 表示操作失败。 |
| [hex_mocap_set_legacy_live_recovery](SDK_PARAMETERS.zh-CN.md#hex_mocap_set_legacy_live_recovery) | 1 设置成功。0 表示句柄无效或 enabled 不为 0、1。 |
| [hex_mocap_set_opposition_assist_enabled](SDK_PARAMETERS.zh-CN.md#hex_mocap_set_opposition_assist_enabled) | 1 设置成功。0 表示句柄无效或 enabled 不为 0、1。 |
| [hex_mocap_set_original_contact_assist](SDK_PARAMETERS.zh-CN.md#hex_mocap_set_original_contact_assist) | 1 表示操作成功，0 表示操作失败。 |
| [hex_mocap_set_palm_process_enable](SDK_PARAMETERS.zh-CN.md#hex_mocap_set_palm_process_enable) | void，无返回值。 |
| [hex_mocap_set_pip_priority_config](SDK_PARAMETERS.zh-CN.md#hex_mocap_set_pip_priority_config) | 1 表示操作成功，0 表示操作失败。 |
| [hex_mocap_set_preserve_r_on_input_loss](SDK_PARAMETERS.zh-CN.md#hex_mocap_set_preserve_r_on_input_loss) | 1 表示操作成功，0 表示操作失败。 |
| [hex_mocap_set_skeleton_definition](SDK_PARAMETERS.zh-CN.md#hex_mocap_set_skeleton_definition) | 1 表示操作成功，0 表示操作失败。 |
| [hex_mocap_set_thumb_g_standard](SDK_PARAMETERS.zh-CN.md#hex_mocap_set_thumb_g_standard) | 1 表示操作成功，0 表示操作失败。 |
| [hex_mocap_seven_step_begin_endpoints](SDK_PARAMETERS.zh-CN.md#hex_mocap_seven_step_begin_endpoints) | 1 已启动。0 表示句柄、掩码、布局、骨架映射、输入或当前标定状态等不满足条件。 |
| [hex_mocap_seven_step_cancel](SDK_PARAMETERS.zh-CN.md#hex_mocap_seven_step_cancel) | 1 已取消。0 表示句柄无效、状态不允许取消或恢复档案失败。 |
| [hex_mocap_seven_step_get_state](SDK_PARAMETERS.zh-CN.md#hex_mocap_seven_step_get_state) | 1 已复制状态，空闲或标定失败时也可返回 1。0 表示句柄、指针或结构大小无效。 |
| [hex_mocap_start_guarded_profile_r](SDK_PARAMETERS.zh-CN.md#hex_mocap_start_guarded_profile_r) | 1 已受理，0 拒绝。已有采集时重复启动会保留原请求。所有选中手同时提交，结果查 `state`。 |
| [hex_mocap_start_r_capture_remount](SDK_PARAMETERS.zh-CN.md#hex_mocap_start_r_capture_remount) | 1 已受理，0 拒绝。持续更新并读取 `hex_mocap_get_r_capture_info`，等待 `state=2`。 |

## 连接、事件与流控制

| 接口 | 原始返回值 |
| --- | --- |
| [hex_partner_config_init](SDK_PARAMETERS.zh-CN.md#hex_partner_config_init) | 1 表示操作成功，0 表示操作失败。 |
| [hex_partner_connect](SDK_PARAMETERS.zh-CN.md#hex_partner_connect) | 1 请求已接受，0 拒绝。最终结果须再查询对应状态。 |
| [hex_partner_create](SDK_PARAMETERS.zh-CN.md#hex_partner_create) | 非空为新句柄。NULL 表示未创建，检查传入配置、资源或文件。成功后须释放句柄。 |
| [hex_partner_create_wired](SDK_PARAMETERS.zh-CN.md#hex_partner_create_wired) | 非空为新句柄。NULL 表示未创建，检查传入配置、资源或文件。成功后须释放句柄。 |
| [hex_partner_destroy](SDK_PARAMETERS.zh-CN.md#hex_partner_destroy) | void，无返回值。 |
| [hex_partner_disconnect](SDK_PARAMETERS.zh-CN.md#hex_partner_disconnect) | 1 表示操作成功，0 表示操作失败。 |
| [hex_partner_get_event](SDK_PARAMETERS.zh-CN.md#hex_partner_get_event) | 1 取得事件，2 暂无更新，0 调用失败。保存已处理的事件序号。 |
| [hex_partner_get_status](SDK_PARAMETERS.zh-CN.md#hex_partner_get_status) | 1 已复制状态，离线也可读取。0 表示句柄、指针或结构大小无效。 |
| [hex_partner_get_timing](SDK_PARAMETERS.zh-CN.md#hex_partner_get_timing) | 1 已复制统计，尚无帧也可读取。0 表示句柄、指针或结构大小无效。 |
| [hex_partner_stream_control](SDK_PARAMETERS.zh-CN.md#hex_partner_stream_control) | 1 已写入流控制命令。0 表示句柄或参数无效、端口未打开、当前操作不允许切换，或写入失败。 |
| [hex_partner_tick](SDK_PARAMETERS.zh-CN.md#hex_partner_tick) | 1 表示操作成功，0 表示操作失败。 |

## 解算流程与角度读数

| 接口 | 原始返回值 |
| --- | --- |
| [hex_mocap_calibrate_angles](SDK_PARAMETERS.zh-CN.md#hex_mocap_calibrate_angles) | 1 表示操作成功，0 表示操作失败。 |
| [hex_mocap_get_angle_neutral](SDK_PARAMETERS.zh-CN.md#hex_mocap_get_angle_neutral) | 1 取得结果。0 表示未取得结果，可能是缺少有效数据、条件尚未满足或参数被拒绝。先核对输入，再读取相应状态。 |
| [hex_mocap_get_driver_display_pose](SDK_PARAMETERS.zh-CN.md#hex_mocap_get_driver_display_pose) | 1 取得结果。0 表示未取得结果，可能是缺少有效数据、条件尚未满足或参数被拒绝。先核对输入，再读取相应状态。 |
| [hex_mocap_get_pipeline_config](SDK_PARAMETERS.zh-CN.md#hex_mocap_get_pipeline_config) | 1 表示操作成功，0 表示操作失败。调用失败时不要使用本次输出。 |
| [hex_mocap_get_pipeline_state](SDK_PARAMETERS.zh-CN.md#hex_mocap_get_pipeline_state) | 1 表示操作成功，0 表示操作失败。调用失败时不要使用本次输出。 |
| [hex_mocap_get_precise_angles](SDK_PARAMETERS.zh-CN.md#hex_mocap_get_precise_angles) | 1 取得结果。0 表示未取得结果，可能是缺少有效数据、条件尚未满足或参数被拒绝。先核对输入，再读取相应状态。 |
| [hex_mocap_get_readout_angles](SDK_PARAMETERS.zh-CN.md#hex_mocap_get_readout_angles) | 1 取得结果。0 表示未取得结果，可能是缺少有效数据、条件尚未满足或参数被拒绝。先核对输入，再读取相应状态。 |
| [hex_mocap_get_source_skeleton_definition](SDK_PARAMETERS.zh-CN.md#hex_mocap_get_source_skeleton_definition) | 1 表示操作成功，0 表示操作失败。调用失败时不要使用本次输出。 |
| [hex_mocap_load_unity_json](SDK_PARAMETERS.zh-CN.md#hex_mocap_load_unity_json) | 1 表示操作成功，0 表示操作失败。 |
| [hex_mocap_set_pipeline_config](SDK_PARAMETERS.zh-CN.md#hex_mocap_set_pipeline_config) | 1 表示操作成功，0 表示操作失败。 |
| [hex_mocap_set_source_skeleton_definition](SDK_PARAMETERS.zh-CN.md#hex_mocap_set_source_skeleton_definition) | 1 表示操作成功，0 表示操作失败。 |

## 录制、回放与广播

| 接口 | 原始返回值 |
| --- | --- |
| [hex_broadcast_encode](SDK_PARAMETERS.zh-CN.md#hex_broadcast_encode) | 大于 0 为所需字节数，含末尾 NUL；小于所需容量时不复制文本，按所需长度重试。0 表示编码失败。 |
| [hex_broadcast_encode_angles](SDK_PARAMETERS.zh-CN.md#hex_broadcast_encode_angles) | 大于 0 为所需字节数，含末尾 NUL；小于所需容量时不复制文本，按所需长度重试。0 表示编码失败。 |
| [hex_broadcast_encode_ex](SDK_PARAMETERS.zh-CN.md#hex_broadcast_encode_ex) | 大于 0 为所需字节数，含末尾 NUL；小于所需容量时不复制文本，按所需长度重试。0 表示编码失败。 |
| [hex_recording_append_frame](SDK_PARAMETERS.zh-CN.md#hex_recording_append_frame) | 1 表示操作成功，0 表示操作失败。 |
| [hex_recording_capture_frame](SDK_PARAMETERS.zh-CN.md#hex_recording_capture_frame) | 1 表示操作成功，0 表示操作失败。 |
| [hex_recording_destroy](SDK_PARAMETERS.zh-CN.md#hex_recording_destroy) | void，无返回值。 |
| [hex_recording_get_info](SDK_PARAMETERS.zh-CN.md#hex_recording_get_info) | 1 表示操作成功，0 表示操作失败。调用失败时不要使用本次输出。 |
| [hex_recording_get_last_error](SDK_PARAMETERS.zh-CN.md#hex_recording_get_last_error) | 返回错误文本所需字节数，含末尾 NUL；容量不足时按返回值重新分配。空错误字符串也需要 1 字节。 |
| [hex_recording_open](SDK_PARAMETERS.zh-CN.md#hex_recording_open) | 非空为新句柄。NULL 表示未创建，检查传入配置、资源或文件。成功后须释放句柄。 |
| [hex_recording_stop](SDK_PARAMETERS.zh-CN.md#hex_recording_stop) | 1 表示操作成功，0 表示操作失败。 |
| [hex_replay_close](SDK_PARAMETERS.zh-CN.md#hex_replay_close) | void，无返回值。 |
| [hex_replay_export_csv](SDK_PARAMETERS.zh-CN.md#hex_replay_export_csv) | 1 表示操作成功，0 表示操作失败。 |
| [hex_replay_get_info](SDK_PARAMETERS.zh-CN.md#hex_replay_get_info) | 1 表示操作成功，0 表示操作失败。调用失败时不要使用本次输出。 |
| [hex_replay_get_state](SDK_PARAMETERS.zh-CN.md#hex_replay_get_state) | 1 表示操作成功，0 表示操作失败。调用失败时不要使用本次输出。 |
| [hex_replay_open](SDK_PARAMETERS.zh-CN.md#hex_replay_open) | 非空为新句柄。NULL 表示未创建，检查传入配置、资源或文件。成功后须释放句柄。 |
| [hex_replay_pause](SDK_PARAMETERS.zh-CN.md#hex_replay_pause) | 1 表示操作成功，0 表示操作失败。 |
| [hex_replay_play](SDK_PARAMETERS.zh-CN.md#hex_replay_play) | 1 表示操作成功，0 表示操作失败。 |
| [hex_replay_read_frame](SDK_PARAMETERS.zh-CN.md#hex_replay_read_frame) | 1 表示操作成功，0 表示操作失败。 |
| [hex_replay_seek_time](SDK_PARAMETERS.zh-CN.md#hex_replay_seek_time) | 1 表示操作成功，0 表示操作失败。 |
| [hex_replay_set_speed](SDK_PARAMETERS.zh-CN.md#hex_replay_set_speed) | 1 表示操作成功，0 表示操作失败。 |
| [hex_replay_tick](SDK_PARAMETERS.zh-CN.md#hex_replay_tick) | 1 表示操作成功，0 表示操作失败。 |

## 设备命令与运行策略

| 接口 | 原始返回值 |
| --- | --- |
| [hex_glove_get_device_id](SDK_PARAMETERS.zh-CN.md#hex_glove_get_device_id) | 1 已写入六位数字和 NUL。0 表示无线会话未运行、暂无有效 ID、句柄或指针无效，或容量小于 7 字节。失败时输出不变。 |
| [hex_glove_get_hardware_info](SDK_PARAMETERS.zh-CN.md#hex_glove_get_hardware_info) | 1 已复制硬件信息，尚无有效报告时也可返回 1。0 表示句柄、手侧、指针或结构大小无效。 |
| [hex_glove_list_ports](SDK_PARAMETERS.zh-CN.md#hex_glove_list_ports) | 1 已取得列表或所需长度；0 参数不合约定、容量不足或枚举失败。没有端口时列表为空，仍包含结尾 NUL。 |
| [hex_glove_send_command](SDK_PARAMETERS.zh-CN.md#hex_glove_send_command) | 1 命令写入成功。0 表示句柄、命令或连接状态无效，或写入失败。双有线返回 0 时可能已有一侧写入成功。 |
| [hex_mocap_get_runtime_policy](SDK_PARAMETERS.zh-CN.md#hex_mocap_get_runtime_policy) | 1 表示操作成功，0 表示操作失败。调用失败时不要使用本次输出。 |
| [hex_mocap_set_runtime_policy](SDK_PARAMETERS.zh-CN.md#hex_mocap_set_runtime_policy) | 1 表示操作成功，0 表示操作失败。 |
