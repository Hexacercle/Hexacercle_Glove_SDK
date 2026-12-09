# 147 项公开接口返回值速查

按功能查阅。点击函数名可查看每个参数、状态字段和调用条件。

## 自适应滤波与稳定性

| 接口 | 原始返回值 |
| --- | --- |
| [hex_mocap_get_adaptive_filter_config](SDK_PARAMETERS.zh-CN.md#hex_mocap_get_adaptive_filter_config) | 1 表示操作成功，0 表示操作失败。调用失败时不要使用本次输出。 |
| [hex_mocap_get_micro_jitter_config](SDK_PARAMETERS.zh-CN.md#hex_mocap_get_micro_jitter_config) | 1 表示操作成功，0 表示操作失败。调用失败时不要使用本次输出。 |
| [hex_mocap_get_stability_revision](SDK_PARAMETERS.zh-CN.md#hex_mocap_get_stability_revision) | 直接返回当前稳定性算法的无符号修订号，本版为 2026120403。 |
| [hex_mocap_set_adaptive_filter_config](SDK_PARAMETERS.zh-CN.md#hex_mocap_set_adaptive_filter_config) | 1 表示操作成功，0 表示操作失败。 |
| [hex_mocap_set_micro_jitter_config](SDK_PARAMETERS.zh-CN.md#hex_mocap_set_micro_jitter_config) | 1 表示操作成功，0 表示操作失败。 |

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

## 显示滤波

| 接口 | 原始返回值 |
| --- | --- |
| [hex_mocap_get_display_filter_config](SDK_PARAMETERS.zh-CN.md#hex_mocap_get_display_filter_config) | 1 表示操作成功，0 表示操作失败。调用失败时不要使用本次输出。 |
| [hex_mocap_set_display_filter_config](SDK_PARAMETERS.zh-CN.md#hex_mocap_set_display_filter_config) | 1 表示操作成功，0 表示操作失败。 |

## 原始手套与设备

| 接口 | 原始返回值 |
| --- | --- |
| [hex_glove_create](SDK_PARAMETERS.zh-CN.md#hex_glove_create) | 非空为新句柄。NULL 表示未创建，检查传入配置、资源或文件。成功后须释放句柄。 |
| [hex_glove_destroy](SDK_PARAMETERS.zh-CN.md#hex_glove_destroy) | void，无返回值。 |
| [hex_glove_get_device_snapshot](SDK_PARAMETERS.zh-CN.md#hex_glove_get_device_snapshot) | 1 已复制设备快照；0 句柄或输出指针无效。 |
| [hex_glove_get_raw_hand_frame](SDK_PARAMETERS.zh-CN.md#hex_glove_get_raw_hand_frame) | 1 表示操作成功，0 表示操作失败。调用失败时不要使用本次输出。 |
| [hex_glove_get_receive_diagnostics](SDK_PARAMETERS.zh-CN.md#hex_glove_get_receive_diagnostics) | 1 表示操作成功，0 表示操作失败。调用失败时不要使用本次输出。 |
| [hex_glove_get_wired_open_mask](SDK_PARAMETERS.zh-CN.md#hex_glove_get_wired_open_mask) | 位掩码。1 左手，2 右手，3 双手，0 表示空集合。 |
| [hex_glove_send_get_route](SDK_PARAMETERS.zh-CN.md#hex_glove_send_get_route) | void，无返回值。 |

## 动捕、模型与校准

| 接口 | 原始返回值 |
| --- | --- |
| [hex_mocap_auto_geometry_skip](SDK_PARAMETERS.zh-CN.md#hex_mocap_auto_geometry_skip) | 1 表示操作成功，0 表示操作失败。 |
| [hex_mocap_cancel_r](SDK_PARAMETERS.zh-CN.md#hex_mocap_cancel_r) | 1 表示操作成功，0 表示操作失败。 |
| [hex_mocap_contact_recapture](SDK_PARAMETERS.zh-CN.md#hex_mocap_contact_recapture) | 1 表示操作成功，0 表示操作失败。 |
| [hex_mocap_create](SDK_PARAMETERS.zh-CN.md#hex_mocap_create) | 非空为新句柄。NULL 表示未创建，检查传入配置、资源或文件。成功后须释放句柄。 |
| [hex_mocap_destroy](SDK_PARAMETERS.zh-CN.md#hex_mocap_destroy) | void，无返回值。 |
| [hex_mocap_driver_config_init](SDK_PARAMETERS.zh-CN.md#hex_mocap_driver_config_init) | 1 表示操作成功，0 表示操作失败。 |
| [hex_mocap_get_auto_geometry_state](SDK_PARAMETERS.zh-CN.md#hex_mocap_get_auto_geometry_state) | 1 表示操作成功，0 表示操作失败。调用失败时不要使用本次输出。 |
| [hex_mocap_get_contact_endpoint_status](SDK_PARAMETERS.zh-CN.md#hex_mocap_get_contact_endpoint_status) | 1 取得结果。0 表示未取得结果，可能是缺少有效数据、条件尚未满足或参数被拒绝。先核对输入，再读取相应状态。 |
| [hex_mocap_get_contact_quality](SDK_PARAMETERS.zh-CN.md#hex_mocap_get_contact_quality) | 1 表示操作成功，0 表示操作失败。调用失败时不要使用本次输出。 |
| [hex_mocap_get_contact_trajectory](SDK_PARAMETERS.zh-CN.md#hex_mocap_get_contact_trajectory) | 1 长度查询或复制成功；0 参数错误或数组不足。若仅容量不足，count 已写入所需样本数。 |
| [hex_mocap_get_display_pose](SDK_PARAMETERS.zh-CN.md#hex_mocap_get_display_pose) | 1 取得结果。0 表示未取得结果，可能是缺少有效数据、条件尚未满足或参数被拒绝。先核对输入，再读取相应状态。 |
| [hex_mocap_get_driver_config](SDK_PARAMETERS.zh-CN.md#hex_mocap_get_driver_config) | 1 表示操作成功，0 表示操作失败。调用失败时不要使用本次输出。 |
| [hex_mocap_get_hand_calib_results](SDK_PARAMETERS.zh-CN.md#hex_mocap_get_hand_calib_results) | 1 表示操作成功，0 表示操作失败。调用失败时不要使用本次输出。 |
| [hex_mocap_get_hand_driver_state](SDK_PARAMETERS.zh-CN.md#hex_mocap_get_hand_driver_state) | 1 表示操作成功，0 表示操作失败。调用失败时不要使用本次输出。 |
| [hex_mocap_get_hand_shape](SDK_PARAMETERS.zh-CN.md#hex_mocap_get_hand_shape) | 1 表示操作成功，0 表示操作失败。调用失败时不要使用本次输出。 |
| [hex_mocap_get_live_render_pose](SDK_PARAMETERS.zh-CN.md#hex_mocap_get_live_render_pose) | 1 取得结果。0 表示未取得结果，可能是缺少有效数据、条件尚未满足或参数被拒绝。先核对输入，再读取相应状态。 |
| [hex_mocap_get_personal_geometry](SDK_PARAMETERS.zh-CN.md#hex_mocap_get_personal_geometry) | 1 表示操作成功，0 表示操作失败。调用失败时不要使用本次输出。 |
| [hex_mocap_get_personal_geometry_status](SDK_PARAMETERS.zh-CN.md#hex_mocap_get_personal_geometry_status) | 1 表示操作成功，0 表示操作失败。调用失败时不要使用本次输出。 |
| [hex_mocap_get_pip_priority_config](SDK_PARAMETERS.zh-CN.md#hex_mocap_get_pip_priority_config) | 1 表示操作成功，0 表示操作失败。调用失败时不要使用本次输出。 |
| [hex_mocap_get_profile_r_changed_mask](SDK_PARAMETERS.zh-CN.md#hex_mocap_get_profile_r_changed_mask) | 位掩码。1 左手，2 右手，3 双手，0 表示空集合。 |
| [hex_mocap_get_profile_zero_mask](SDK_PARAMETERS.zh-CN.md#hex_mocap_get_profile_zero_mask) | 位掩码。1 左手，2 右手，3 双手，0 表示空集合。 |
| [hex_mocap_get_r_capture_diagnostic](SDK_PARAMETERS.zh-CN.md#hex_mocap_get_r_capture_diagnostic) | 1 表示操作成功，0 表示操作失败。调用失败时不要使用本次输出。 |
| [hex_mocap_get_r_capture_info](SDK_PARAMETERS.zh-CN.md#hex_mocap_get_r_capture_info) | 1 表示操作成功，0 表示操作失败。调用失败时不要使用本次输出。 |
| [hex_mocap_get_skeleton_definition](SDK_PARAMETERS.zh-CN.md#hex_mocap_get_skeleton_definition) | 1 表示操作成功，0 表示操作失败。调用失败时不要使用本次输出。 |
| [hex_mocap_profile_import](SDK_PARAMETERS.zh-CN.md#hex_mocap_profile_import) | 1 表示操作成功，0 表示操作失败。 |
| [hex_mocap_profile_points_json](SDK_PARAMETERS.zh-CN.md#hex_mocap_profile_points_json) | 1 长度查询或 JSON 写入成功；0 表示没有可导出的点表、参数无效、写入容量不足或生成失败。 |
| [hex_mocap_profile_save](SDK_PARAMETERS.zh-CN.md#hex_mocap_profile_save) | 1 表示操作成功，0 表示操作失败。 |
| [hex_mocap_set_driver_config](SDK_PARAMETERS.zh-CN.md#hex_mocap_set_driver_config) | 1 表示操作成功，0 表示操作失败。 |
| [hex_mocap_set_hand_shape](SDK_PARAMETERS.zh-CN.md#hex_mocap_set_hand_shape) | 1 表示操作成功，0 表示操作失败。 |
| [hex_mocap_set_legacy_live_recovery](SDK_PARAMETERS.zh-CN.md#hex_mocap_set_legacy_live_recovery) | 1 表示操作成功，0 表示操作失败。 |
| [hex_mocap_set_opposition_assist_enabled](SDK_PARAMETERS.zh-CN.md#hex_mocap_set_opposition_assist_enabled) | 1 表示操作成功，0 表示操作失败。 |
| [hex_mocap_set_original_contact_assist](SDK_PARAMETERS.zh-CN.md#hex_mocap_set_original_contact_assist) | 1 表示操作成功，0 表示操作失败。 |
| [hex_mocap_set_palm_process_enable](SDK_PARAMETERS.zh-CN.md#hex_mocap_set_palm_process_enable) | void，无返回值。 |
| [hex_mocap_set_pip_priority_config](SDK_PARAMETERS.zh-CN.md#hex_mocap_set_pip_priority_config) | 1 表示操作成功，0 表示操作失败。 |
| [hex_mocap_set_preserve_r_on_input_loss](SDK_PARAMETERS.zh-CN.md#hex_mocap_set_preserve_r_on_input_loss) | 1 表示操作成功，0 表示操作失败。 |
| [hex_mocap_set_skeleton_definition](SDK_PARAMETERS.zh-CN.md#hex_mocap_set_skeleton_definition) | 1 表示操作成功，0 表示操作失败。 |
| [hex_mocap_set_thumb_g_standard](SDK_PARAMETERS.zh-CN.md#hex_mocap_set_thumb_g_standard) | 1 表示操作成功，0 表示操作失败。 |
| [hex_mocap_seven_step_begin_endpoints](SDK_PARAMETERS.zh-CN.md#hex_mocap_seven_step_begin_endpoints) | 1 请求已接受，0 拒绝。最终结果须再查询对应状态。 |
| [hex_mocap_seven_step_cancel](SDK_PARAMETERS.zh-CN.md#hex_mocap_seven_step_cancel) | 1 表示操作成功，0 表示操作失败。 |
| [hex_mocap_seven_step_get_state](SDK_PARAMETERS.zh-CN.md#hex_mocap_seven_step_get_state) | 1 表示操作成功，0 表示操作失败。调用失败时不要使用本次输出。 |
| [hex_mocap_start_guarded_profile_r](SDK_PARAMETERS.zh-CN.md#hex_mocap_start_guarded_profile_r) | 1 请求已接受，0 拒绝。最终结果须再查询对应状态。 |
| [hex_mocap_start_r_capture_remount](SDK_PARAMETERS.zh-CN.md#hex_mocap_start_r_capture_remount) | 1 请求已接受，0 拒绝。最终结果须再查询对应状态。 |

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
| [hex_partner_get_status](SDK_PARAMETERS.zh-CN.md#hex_partner_get_status) | 1 表示操作成功，0 表示操作失败。调用失败时不要使用本次输出。 |
| [hex_partner_get_timing](SDK_PARAMETERS.zh-CN.md#hex_partner_get_timing) | 1 表示操作成功，0 表示操作失败。调用失败时不要使用本次输出。 |
| [hex_partner_stream_control](SDK_PARAMETERS.zh-CN.md#hex_partner_stream_control) | 1 已写入流控制命令；0 请求被拒或写入失败。开流后等待 STREAMING 或新帧掩码，停流后检查 STREAM_PAUSED。 |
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

## 压力数据

| 接口 | 原始返回值 |
| --- | --- |
| [hex_pressure_create](SDK_PARAMETERS.zh-CN.md#hex_pressure_create) | 非空为新句柄。NULL 表示未创建，检查传入配置、资源或文件。成功后须释放句柄。 |
| [hex_pressure_destroy](SDK_PARAMETERS.zh-CN.md#hex_pressure_destroy) | void，无返回值。 |
| [hex_pressure_get_snapshot](SDK_PARAMETERS.zh-CN.md#hex_pressure_get_snapshot) | 1 取得结果。0 表示未取得结果，可能是缺少有效数据、条件尚未满足或参数被拒绝。先核对输入，再读取相应状态。 |

## 压力连接

| 接口 | 原始返回值 |
| --- | --- |
| [hex_pressure_connection_config_init](SDK_PARAMETERS.zh-CN.md#hex_pressure_connection_config_init) | 1 表示操作成功，0 表示操作失败。 |
| [hex_pressure_connection_create](SDK_PARAMETERS.zh-CN.md#hex_pressure_connection_create) | 非空为新句柄。NULL 表示未创建，检查传入配置、资源或文件。成功后须释放句柄。 |
| [hex_pressure_connection_destroy](SDK_PARAMETERS.zh-CN.md#hex_pressure_connection_destroy) | void，无返回值。 |
| [hex_pressure_connection_get_status](SDK_PARAMETERS.zh-CN.md#hex_pressure_connection_get_status) | 1 表示操作成功，0 表示操作失败。调用失败时不要使用本次输出。 |
| [hex_pressure_connection_start](SDK_PARAMETERS.zh-CN.md#hex_pressure_connection_start) | 1 请求已接受，0 拒绝。最终结果须再查询对应状态。 |
| [hex_pressure_connection_update](SDK_PARAMETERS.zh-CN.md#hex_pressure_connection_update) | 大于 0 为本次接收帧数；0 为本轮未产出帧（含等待或重连）；−1 表示句柄、时钟或更新异常。端口故障另外记录在连接状态中。 |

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
| [hex_glove_get_device_id](SDK_PARAMETERS.zh-CN.md#hex_glove_get_device_id) | 1 取得结果。0 表示未取得结果，可能是缺少有效数据、条件尚未满足或参数被拒绝。先核对输入，再读取相应状态。 |
| [hex_glove_get_hardware_info](SDK_PARAMETERS.zh-CN.md#hex_glove_get_hardware_info) | 1 表示操作成功，0 表示操作失败。调用失败时不要使用本次输出。 |
| [hex_glove_list_ports](SDK_PARAMETERS.zh-CN.md#hex_glove_list_ports) | 1 已取得列表或所需长度；0 参数不合约定、容量不足或枚举失败。没有端口时列表为空，仍包含结尾 NUL。 |
| [hex_glove_send_command](SDK_PARAMETERS.zh-CN.md#hex_glove_send_command) | 1 表示操作成功，0 表示操作失败。 |
| [hex_mocap_get_runtime_policy](SDK_PARAMETERS.zh-CN.md#hex_mocap_get_runtime_policy) | 1 表示操作成功，0 表示操作失败。调用失败时不要使用本次输出。 |
| [hex_mocap_set_runtime_policy](SDK_PARAMETERS.zh-CN.md#hex_mocap_set_runtime_policy) | 1 表示操作成功，0 表示操作失败。 |

## 防穿模

| 接口 | 原始返回值 |
| --- | --- |
| [hex_mocap_get_self_collision_config](SDK_PARAMETERS.zh-CN.md#hex_mocap_get_self_collision_config) | 1 表示操作成功，0 表示操作失败。调用失败时不要使用本次输出。 |
| [hex_mocap_set_self_collision_config](SDK_PARAMETERS.zh-CN.md#hex_mocap_set_self_collision_config) | 1 表示操作成功，0 表示操作失败。 |

## 输出时间同步

| 接口 | 原始返回值 |
| --- | --- |
| [hex_mocap_get_output_sync_config](SDK_PARAMETERS.zh-CN.md#hex_mocap_get_output_sync_config) | 1 表示操作成功，0 表示操作失败。调用失败时不要使用本次输出。 |
| [hex_mocap_get_output_sync_frame](SDK_PARAMETERS.zh-CN.md#hex_mocap_get_output_sync_frame) | 1 已复制同步帧，可能有手无效；0 参数无效或尚无可读取的已发布帧。 |
| [hex_mocap_output_sync_config_init](SDK_PARAMETERS.zh-CN.md#hex_mocap_output_sync_config_init) | 1 表示操作成功，0 表示操作失败。 |
| [hex_mocap_set_output_sync_config](SDK_PARAMETERS.zh-CN.md#hex_mocap_set_output_sync_config) | 1 表示操作成功，0 表示操作失败。 |
