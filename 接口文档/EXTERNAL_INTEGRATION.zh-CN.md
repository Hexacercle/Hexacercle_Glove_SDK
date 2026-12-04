# C++ 连接与快照接入

每手 21 个局部、世界四元数的读取代码与姿态 JSON 导出见[骨骼使用说明](12.04说明文档.md)。

12.04 的档案保存、板包加载及只读点表导出见[校准档案、板载包与 Q17 点表](PROFILE_FILES.zh-CN.md)。

按 [库文件说明](library/README.zh-CN.md) 配置 `library/include`、链接库和对应动态库。C++17 示例可从 [examples](../examples/README.md) 编译运行。

1. 依次调用 `hex_glove_create`、`hex_mocap_create(glove)` 和 `hex_external_create(glove, mocap)`。为显示姿态加载与设备匹配的 `.hexprofile`，或为模型设置 21 节点定义。
2. 通过 `hex_external_start(external, port)` 打开单接收器，或用 `hex_glove_start_wired(glove, left_port, right_port)` 打开两路直连。Windows 使用 `COM` 端口，Linux 使用 `/dev/ttyUSB*` 等设备路径。由 Android USB Host 打开端口时，使用单路或双路回调。[Android 接入](ANDROID_INTEGRATION.zh-CN.md)
3. 定时调用 `hex_external_update(external)`，成功后给 `HexExternalFrame` 的 `struct_size` 赋 `sizeof(frame)`，调用 `hex_external_get_frame(external, &frame)`。根据新帧、跟踪与角度有效位消费数据。
4. 有明确的重新佩戴流程时先执行 R 校准，再让手指出于伸直中立姿态并调用 `hex_external_calibrate_angles`。按应用意图保存个人档案。
5. 应用自行管理重连时，换设备或重连后调用 `hex_external_reset` 清除旧快照与 Hub 零位。结束时依次停止采集，释放 external、mocap 和 glove。

每组句柄由同一个业务线程推进。应用自行调用 `hex_mocap_update` 时，接下来使用 `hex_external_capture` 生成快照。通过 `hex_partner_tick` 管理连接时，直接读取该轮快照和状态。[自动连接工作流](PARTNER_INTEGRATION.zh-CN.md)

```cpp
HexExternalFrame frame{};
frame.struct_size = sizeof(frame);
if (hex_external_update(external) && hex_external_get_frame(external, &frame)) {
    for (int hand = 0; hand < 2; ++hand) {
        const uint32_t bit = 1u << hand;
        if ((frame.fresh_hand_mask & frame.tracked_hand_mask & bit) != 0) {
            // Read tracked joints through frame.pose[hand].tracked_mask.
            // Read frame.flexion_deg[hand] when frame.angle_valid_mask has this bit.
        }
    }
}
```

失败时先调用 `hex_external_get_last_error` 保存本次错误。若 `hex_external_start` 失败且错误码为 3，再从同一 glove 句柄读取 `hex_glove_get_last_open_error`。两者可区分打开系统端口、配置串口、发送启动命令等阶段。[返回值与状态码速查](STATUS_CODES.zh-CN.md) · [客户自检与故障定位](DEBUGGING.zh-CN.md)

完整命令行示例提供档案加载、普通 R、时间戳和 CSV／JSONL 输出。[快照示例源码](../examples/external_snapshot/main.cpp)
