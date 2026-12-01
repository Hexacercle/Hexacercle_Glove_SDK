# Hexacercle 手套 SDK 对外 API

各目标使用相同的 C API 头文件。包含根目录为 `library/include`。准确声明及结构体布局见同名头文件。[库文件选择](library/README.zh-CN.md) · [函数参数手册](EXTERNAL_API_PARAMETERS.zh-CN.md)

| 用途 | 头文件 | 入口 |
| --- | --- | --- |
| 打开单接收器串口、读原始数据和诊断 | `hex_glove_api.h` | `hex_glove_start`、`hex_glove_get_raw_hand_frame`、`hex_glove_get_last_open_error` |
| 打开左右两路有线串口 | `hex_glove_api.h` | `hex_glove_start_wired`、`hex_glove_get_wired_open_mask`、`hex_glove_get_last_wired_open_error` |
| 使用宿主打开的接收器或两个数据口 | `hex_glove_api.h` | `HexGloveExternalIo`、`hex_glove_start_external`、`hex_glove_start_wired_external` |
| 读取接收器 ID 和手套硬件信息 | `hex_runtime_api.h` | `hex_glove_get_device_id`、`hex_glove_request_device_id`、`hex_glove_get_hardware_info` |
| 管理单接收器或双有线的连接与重连 | `hex_partner_api.h` | `hex_partner_create`、`hex_partner_create_wired`、`hex_partner_tick`、`hex_partner_get_status` |
| 加载档案、更新并读取双手快照 | `hex_external_api.h` | `hex_external_profile_load`、`hex_external_update`、`hex_external_get_frame` |
| 执行快速 R、两姿态七步和读取模型姿态 | `hex_mocap_api.h` | `hex_mocap_start_r_capture`、`hex_mocap_seven_step_begin_endpoints`、`hex_mocap_get_display_pose` |
| 读取详细关节角 | `hex_angles_api.h` | `hex_angles_get_snapshot`、`hex_angle_hub_update` |
| 核对运行库及结构大小 | `hex_adaptive_filter_api.h`、`hex_mocap_api.h` | `hex_mocap_get_stability_revision`、`hex_mocap_get_abi_info` |

`HexExternalFrame` 的左手索引为 `0`、掩码为 `1`，右手索引为 `1`、掩码为 `2`。宿主每轮推进一次 SDK，按手检查 `fresh_hand_mask`、`tracked_hand_mask` 和对应的 `pose[hand].tracked_mask`。角度用 `angle_valid_mask` 判断有效性，`flexion_deg[hand]` 依次提供拇指 CMC/MCP/IP 和食指至小指的 MCP/PIP/DIP，共 15 个角度，单位为度。快照的 `host_timestamp_ms` 使用主机单调时间，双手姿态各自保留 SDK 时间戳和帧序号。

接收器 ID 为六位 ASCII，缓冲区至少七字节。`hex_glove_get_device_id` 返回 `1` 时缓冲区中有可用 ID。`hex_glove_request_device_id` 可重发请求，返回 `1` 代表写入请求成功。左右手的物理标识和档案绑定由应用按工作流管理。

骨骼关节位置以米为单位。`HexMocapDisplayPose` 提供世界姿态、局部旋转、父节点索引及有效位。模型与个人档案须匹配真实佩戴。读取档案或恢复连接后可按所用流程更新传感器 R 和角度零位，再开始采集。[接入步骤和示例](EXTERNAL_INTEGRATION.zh-CN.md)
