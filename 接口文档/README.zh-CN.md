# 公开 SDK 接入说明

| 要解决的问题 | 阅读入口 |
| --- | --- |
| 每个函数怎样传参、返回后应该查什么 | [125 项逐接口参数、返回值与状态](SDK_PARAMETERS.zh-CN.md) |
| 重新佩戴后如何校准、何时可以使用新零位 | [平掌 R 采集](#flat-r) · [诊断步骤](DEBUGGING.zh-CN.md#r-debug) |
| 接收器握手、校验错误、缺手和骨架静止 | [调试指南](DEBUGGING.zh-CN.md) |
| 多个接收器如何标记数据来源 | [接收器 ID 和手侧](#receiver-id) · [状态字段](SDK_STATUS.zh-CN.md#input-freshness) |
| 标定界面怎样显示六个动作 | [端点标定与进度示例](#q17) · [卡住时如何排查](DEBUGGING.zh-CN.md#endpoint-debug) |
| 按左右手读取型号、尺码和产品枚举 | [手套型号与尺码](#glove-model) |
| 根据函数名立即查返回值 | [返回值速查](SDK_RESULTS.zh-CN.md) |
| 状态字段中的整数和位掩码各表示什么 | [状态码字典](SDK_STATUS.zh-CN.md) |
| 接入 Windows 正式 Qt 程序使用的模型辅助接口 | [独立 FBX 控件](QT_FBX.zh-CN.md) |
| 对照可以编译的 C 和 Qt 程序 | [示例及构建说明](../examples/README.md) |

## 从创建会话到读取骨架

**无线接入从这 12 个函数开始。** 这是读取实时骨架的一条基础路径。需要恢复已有配置时再[导入档案](SDK_PARAMETERS.zh-CN.md#hex_mocap_profile_import)，重新佩戴后可按需进行[平掌 R](#flat-r)。

| 时机 | 按顺序调用 | 处理要点 |
| --- | --- | --- |
| 创建与连接 | `hex_glove_create` → `hex_mocap_create` → `hex_partner_config_init` → `hex_partner_create` → `hex_partner_connect` | 配置清零后先填 `struct_size`，初始化再按需指定端口。`external` 传 NULL。创建返回 NULL 或初始化、连接返回 0 时停止这条路径并清理已创建的句柄。连接返回 1 表示已受理。 |
| 每帧更新 | `hex_partner_tick` → `hex_partner_get_status` | 与连接操作使用同一线程和单调毫秒时钟。更新失败时尝试查 `phase` 和 `last_error`。若状态读取也失败，丢弃本次输出。 |
| 按新帧手侧读取 | `hex_mocap_get_display_pose` | 更新和状态读取均成功后看 `fresh_hand_mask`。位 0 对应左手、位 1 对应右手。每个有新帧的手侧调用一次，分别传 0 或 1。返回 0 时跳过该手。 |
| 断开与释放 | `hex_partner_disconnect` → `hex_partner_destroy` → `hex_mocap_destroy` → `hex_glove_destroy` | 先停止轮询，释放借用句柄的组件。只清理已创建的对象。 |

状态和姿态输出在调用前分别清零并设置 `struct_size`。读取实时跟踪节点时，检查 [valid_mask 与 tracked_mask](SDK_STATUS.zh-CN.md#input-freshness) 的交集。双有线连接用 [hex_partner_create_wired](SDK_PARAMETERS.zh-CN.md#hex_partner_create_wired) 代替无线创建函数，传入左右两个独立端口。[连接排障](DEBUGGING.zh-CN.md) · [运行 C 示例](../examples/README.md)

<a id="receiver-id"></a>
## 在多接收器环境区分左右手

无线接收器的短回复和扩展回复都可提供六位数字 ID。连接时 SDK 自动请求 ID。通道握手成功后，等待可选 ID 的时间最长约 500 毫秒。超时仍可开流。保持 `hex_partner_tick` 更新，按应用设定的时限查询 [hex_glove_get_device_id](SDK_PARAMETERS.zh-CN.md#hex_glove_get_device_id)，避免在更新线程中循环等待。

同一接收器的左右手可分别记作 `000123-L` 和 `000123-R`。在会话所在的线程调用 [hex_glove_get_logical_source_id](library/include/hex_glove/hex_glove_source_id.h) 即可得到这个编号。它是头文件内联函数，链接时复用已有的公开接口。输出缓冲区至少需要 9 字节，含末尾 NUL。

~~~c
#include "hex_glove/hex_glove_source_id.h"

void read_source(HexGloveHandle glove, int hand) {
    char label[HEX_GLOVE_SOURCE_ID_CAPACITY];
    int rc = hex_glove_get_logical_source_id(glove, hand, label, sizeof(label));
    if (rc == HEX_GLOVE_SOURCE_ID_OK) {
        /* 在这里将 label 复制到本次连接的业务记录。 */
    } else if (rc == HEX_GLOVE_SOURCE_ID_NOT_READY) {
        /* 等待后续更新，达到应用时限后停止查询。 */
    } else {
        /* 记录错误码 rc。双有线连接改用端口和手侧。 */
    }
}
~~~

必须检查 `rc == HEX_GLOVE_SOURCE_ID_OK`。结果为 0 时尚未就绪。负数分别表示参数错误（-1）、容量不足（-2）、有线端口已打开（-3）。详见[来源标识返回码](SDK_STATUS.zh-CN.md#HexGloveSourceIdResult)。

**此编号标识接收器和手侧，不能用作单只手套的出厂 SN。** 同一接收器更换同侧手套时编号不变。手套换到其他接收器时请重新绑定。请保留前导零，型号和尺码不能用于唯一标识设备。双有线模式按左右端口和手侧管理。确认当前有没有手套数据时另查[新帧标志](SDK_STATUS.zh-CN.md#input-freshness)。[读不到 ID 时的检查步骤](DEBUGGING.zh-CN.md#id-debug)

<a id="flat-r"></a>
## 平掌 R 采集

R 用平掌姿态建立参考零位。先等目标手有连续输入，再让使用者伸直手指、保持手掌平稳。调用时用 `hand_mask` 选择左手（1）、右手（2）或双手（3）。只接一只手时就选该侧。

| 何时使用 | 启动函数 | 时长范围 |
| --- | --- | --- |
| 至少一只目标手有手势档案，想保留其手指参考 | [受保护的档案 R](SDK_PARAMETERS.zh-CN.md#hex_mocap_start_guarded_profile_r) | 0.5 至 10 秒 |
| 没有档案，或需要按新佩戴位置重建安装零位 | [重新佩戴 R](SDK_PARAMETERS.zh-CN.md#hex_mocap_start_r_capture_remount) | 0.05 至 10 秒。建议从 2 秒开始 |

双手受保护采集时，两手可以先后稳定，先稳定的一侧须用新帧再次确认。轻微抖动或平掌偏差有机会在本轮内恢复。请保持双手平展，等所有选中手一起提交。仅一侧有手势档案时，另一侧按普通平掌采集。

在已连接的会话上，用同一线程执行以下步骤。

1. 点击校准时只调用一次 `start_flat_r`。返回 0 时先查诊断。返回 1 时继续采集。
2. 持续调用 [hex_partner_tick](SDK_PARAMETERS.zh-CN.md#hex_partner_tick)，每次更新后用 `read_flat_r` 读取状态。状态读取成功后再看 `info.state`。
3. `state=1` 时继续等待。**只有 `state=2` 才能使用新零位。** `state=3` 时调用 `read_r_error`，记录 `stage`、`reason` 和 `failed_hand`。`state=4` 表示已取消。

~~~c
#include "hex_glove/hex_mocap_api.h"

/* 用户发起校准时调用一次。mask 为 1、2 或 3。 */
int start_flat_r(HexMocapHandle h, int mask) {
    if (hex_mocap_get_profile_zero_mask(h) & mask)
        return hex_mocap_start_guarded_profile_r(h, mask, 2.0f);
    return hex_mocap_start_r_capture_remount(h, mask, 2.0f);
}

/* 每次更新会话后读取。返回值只表示能否读到状态。 */
int read_flat_r(HexMocapHandle h, HexMocapRCaptureInfo *info) {
    if (!info) return 0;
    info->struct_size = sizeof(*info);
    return hex_mocap_get_r_capture_info(h, info);
}

/* 受理失败或 state 为 3 时，在重试前读取。 */
int read_r_error(HexMocapHandle h, HexMocapRCaptureDiagnostic *d) {
    if (!d) return 0;
    d->struct_size = sizeof(*d);
    d->version = 1;
    return hex_mocap_get_r_capture_diagnostic(h, d);
}
~~~

以上三个辅助函数由示例定义。调用者将 `HexMocapRCaptureInfo` 和 `HexMocapRCaptureDiagnostic` 结构清零后传入，读取函数返回 0 时丢弃本次输出。使用 [R 状态表](SDK_STATUS.zh-CN.md#HexMocapRCaptureState)和[调试指南](DEBUGGING.zh-CN.md#r-debug)定位停在 99%、缺手与姿态偏差。

<a id="q17"></a>
## 用六个动作完成端点标定

12.31 的 [hex_mocap_seven_step_begin_endpoints](SDK_PARAMETERS.zh-CN.md#hex_mocap_seven_step_begin_endpoints) 沿用七个阶段编号。界面把阶段 1 和 2 合在同一个平掌动作里。两个阶段之间继续自然伸直手指，**拇指保持原位**。握拳后，分别用食指、中指、无名指和小指与拇指接触。

1. 确认所选手有连续新帧，传入 `hand_mask`（左 1、右 2、双手 3）。点击开始时只发起一次。返回 1 后继续在会话线程调用 `hex_partner_tick`。
2. 每次更新后读取 `HexMocapSevenStepState`。`step` 决定动作，`progress` 是当前阶段的进度。下面的辅助函数返回 1 表示读到了流程状态，返回 0 时丢弃本次输出。
3. 阶段 4 至 7 分手读取 [hex_mocap_get_contact_endpoint_status](SDK_PARAMETERS.zh-CN.md#hex_mocap_get_contact_endpoint_status)。M7 只采掐合，M11 先捏合再掐合，切换时可以松开。双手混用时按各自 `phase` 提示，M7 可能先等待 M11 完成捏合。
4. **仅 `state=2` 表示完成。** 这时可[保存档案](SDK_PARAMETERS.zh-CN.md#hex_mocap_profile_save)。`state=3` 表示已取消，`state=4` 时先记录 `step` 和 `pending_mask`，再决定是否[重采当前手指或取消](DEBUGGING.zh-CN.md#endpoint-debug)。

~~~c
#include "hex_glove/hex_mocap_api.h"

/* s 接收原始状态。gesture 为界面动作 1..6，0 表示当前没有动作。 */
int read_endpoint_progress(HexMocapHandle h, HexMocapSevenStepState *s,
                           unsigned *gesture, float *fraction) {
    if (!s || !gesture || !fraction) return 0;
    s->struct_size = sizeof(*s);
    if (!hex_mocap_seven_step_get_state(h, s)) return 0;
    *gesture = 0;
    *fraction = 0.f;
    if (s->step < 1 || s->step > 7 || s->state == 0) return 1;
    *gesture = s->step <= 2 ? 1 : s->step - 1;
    *fraction = s->step == 1 ? 5.f * s->progress / 7.f :
                s->step == 2 ? (5.f + 2.f * s->progress) / 7.f : s->progress;
    return 1;
}
~~~

`completed_steps` 保持七位。检查阶段 `step` 的完成位时，先确认范围为 1 至 7，再计算 `1u << (step - 1)`。平掌动作的两阶段都完成时，`(completed_steps & 3u) == 3u`。详见[阶段和状态表](SDK_STATUS.zh-CN.md#seven)。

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


<a id="glove-model"></a>
## 读取手套型号和尺码

连接成功后，在已有手套句柄上调用 [hex_glove_get_hardware_info](SDK_PARAMETERS.zh-CN.md#hex_glove_get_hardware_info)。左手传 0，右手传 1。请同步替换主库和头文件，避免把旧库未填写的字节误读为普通款。

```c
#include "hex_glove/hex_runtime_api.h"
#include <stdio.h>

void print_glove(HexGloveHandle glove, int hand) {
    HexGloveHardwareInfo hw = {0};
    hw.struct_size = sizeof(hw);
    if (hex_glove_get_hardware_info(glove, hand, &hw) && hw.valid) {
        printf("model=%d layout=%d size=%d\n", hw.glove_model, hw.layout, hw.glove_size);
    }
}
```

`valid` 只说明版本字段有效。先按 `layout` 的 7 或 11 区分 M7、M11。再看 `glove_model`，0 为普通款，1、2、3 分别表示 Pro Q、Pro F、Pro S。`glove_size` 的 0、1、2、3 分别对应 S、M、L、XL。两个字段独立判断，未知值为 -1。硬件报告不足 18 字节时两项均为 -1。

如需显示设备快照中的产品名称，按 [产品枚举](SDK_STATUS.zh-CN.md#HexGloveProductLine) 解读 `product_left` 和 `product_right`。例如 M7 Pro S 的 `glove_model` 为 3，快照的产品码为 6。旧设备缺少型号字节时，快照可能仍按布局显示普通款。用 [型号字段](SDK_STATUS.zh-CN.md#HexGloveModel) 确认设备实际报告的型号。
