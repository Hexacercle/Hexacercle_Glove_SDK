# 公开 SDK 接入说明

| 要解决的问题 | 阅读入口 |
| --- | --- |
| 每个函数怎样传参、返回后应该查什么 | [125 项逐接口参数、返回值与状态](SDK_PARAMETERS.zh-CN.md) |
| 接收器握手、校验错误、缺手和骨架静止 | [调试指南](DEBUGGING.zh-CN.md) |
| 根据函数名立即查返回值 | [返回值速查](SDK_RESULTS.zh-CN.md) |
| 状态字段中的整数和位掩码各表示什么 | [状态码字典](SDK_STATUS.zh-CN.md) |
| 接入 Windows 正式 Qt 程序使用的模型辅助接口 | [独立 FBX 控件](QT_FBX.zh-CN.md) |
| 对照可以编译的 C 和 Qt 程序 | [示例及构建说明](../examples/README.md) |

## 从创建会话到读取骨架

1. 创建手套句柄，再基于它创建动捕句柄。创建失败返回 NULL；后一个句柄依赖前一个句柄的生命周期。
2. 清零 HexPartnerConfig、填写 struct_size，再调用 hex_partner_config_init。无线接收器使用 hex_partner_create；双有线使用 hex_partner_create_wired，传入左右两个独立端口。正式 Qt 程序将 external 参数传 NULL。
3. 用单调毫秒时钟调用 hex_partner_connect，随后在同一线程持续调用 hex_partner_tick；用 hex_partner_get_status 读取当前状态。phase、operation_state、last_error 是三个不同的字段。连接受理后仍需等待有效手数据。
4. fresh_hand_mask 的第 0 位对应左手，第 1 位对应右手。用 hex_mocap_get_display_pose 获取目标手姿态，只使用 valid_mask 对应的骨骼槽；实时跟踪另看 tracked_mask。
5. 结束时断开连接，依次销毁 partner、mocap、glove。关闭源会话前先处理所有借用该句柄的组件。

## 正确处理事件轮询

下面的片段在已有 partner 会话上调用。cursor 由调用方为每个会话保留，初值为 0。

```c
#include "hex_glove/hex_partner_api.h"

int poll_one_event(HexPartnerHandle partner, uint32_t *cursor) {
    HexPartnerEvent event = {0};
    event.struct_size = sizeof(event);
    int rc = hex_partner_get_event(partner, *cursor, &event);
    if (rc == 1) {
        *cursor = event.sequence;
        /* event.kind 标识发生了什么，event.error 标识该事件的故障原因。 */
    }
    return rc;
}
```

返回 2 时保留 cursor，下次轮询。返回 0 时检查句柄、指针和结构大小。使用[事件码表](SDK_STATUS.zh-CN.md#HexPartnerEventKind)解读 kind、用[连接错误码表](SDK_STATUS.zh-CN.md#HexPartnerError)解读 error。

## 档案点表与两次调用

首次调用 hex_mocap_profile_points_json 时传入空输出指针、容量 0 及有效的 required_size 指针。成功后按返回的字节数分配缓存，再次调用，只有第二次成功才读取文本。这里函数返回 1 表示成功，所需长度在输出参数中。广播编码函数则直接返回字节数，含末尾 NUL。两者可在[返回值速查](SDK_RESULTS.zh-CN.md)分别核对。
