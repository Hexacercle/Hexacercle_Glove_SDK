# 多设备接入时，如何区分每只手的数据来源

无线接收器返回六位十进制编码。SDK 将这个编码和手侧组合成 `source_id`。例如，同一接收器 `001205` 的左手数据标为 **`001205-L`**，右手标为 **`001205-R`**。单手使用也适用，另一只手无需开机。请按字符串存储，保留前导零。

| 现场操作 | 编号会怎样 |
| --- | --- |
| 同一接收器换 USB 口或重新连接 | 再次读到同一接收器编码后，同侧编号不变 |
| 同一接收器把左手套换成另一只左手套 | 仍为原来的 `…-L`。这个编号标识接收器上的左手位置 |
| 同一只左手套改配另一台编码不同的接收器 | 随新接收器改变。例如从 `001205-L` 变为 `114205-L` |
| 同一台接收器只连接了一只手 | 接收器编码就绪后可计算两个位置的编号。只有该手产生新数据时，才给它记录数据 |
| 两路有线直连 | 当前接口没有共享接收器编码，无法用此规则生成编号 |

**业务字段建议用 `source_id`，界面可以叫“逻辑编号”。** 如果客户要求换接收器后仍能认出同一只实体手套，则需要另行读取每只手套的持久硬件 SN，或由业务系统维护实体手套的资产编号与配对记录。本接口无法据此证明满足某项设备 SN 规范。

## C 和 C++ 接口

包含 `hex_glove/hex_glove_source_id.h`。此函数在头文件内实现，使用 12.01 已有的库函数，无须替换 DLL 或 SO。在同一个业务线程上传入接收器对应的 glove 句柄。`hand=0` 为左，`hand=1` 为右。输出缓冲区至少需要 **9 字节**（六位数字、连字符、一个手侧字母和结尾 NUL）。

```c
int hex_glove_get_logical_source_id(HexGloveHandle glove, int hand,
                                    char* output, uint32_t capacity);
```

| 返回值 | 常量 | 客户应如何处理 |
| --- | --- | --- |
| 1 | `HEX_GLOVE_SOURCE_ID_OK` | 输出可用。单独检查目标手的新帧位，决定是否把本轮数据归到这个编号 |
| 0 | `HEX_GLOVE_SOURCE_ID_NOT_READY` | 接收器编码当前不可读。可能尚未连接、已断开或正在等 ID 回复。继续推进已有连接，后续轮询 |
| −1 | `HEX_GLOVE_SOURCE_ID_INVALID_ARGUMENT` | 句柄或输出指针为空，或 `hand` 超出 0、1 |
| −2 | `HEX_GLOVE_SOURCE_ID_BUFFER_TOO_SMALL` | 输出缓冲区太小。改用 `char id[HEX_GLOVE_SOURCE_ID_CAPACITY]` |
| −3 | `HEX_GLOVE_SOURCE_ID_WIRED_UNSUPPORTED` | 检测到已打开的双有线端口。该模式无法读取共享接收器编码；两端都已关闭时也可能返回 0 |

**只在返回值等于 1 时使用输出。** 负值也是 C 的真值，不能写成 `if (rc)`。失败时，只要输出指针非空且容量大于零，函数就把首字节置零。读取函数不发送命令，也不等待回复。

下面的 C++ 代码假定 `frame` 是同一会话刚成功读取的快照。它只给有新跟踪数据的手打印编号。

```cpp
#include "hex_glove/hex_external_api.h"
#include "hex_glove/hex_glove_source_id.h"
#include <cstdio>

void log_sources(HexGloveHandle glove, const HexExternalFrame& frame) {
    for (int hand = 0; hand < 2; ++hand) {
        if (!(frame.fresh_hand_mask & (1u << hand))) continue;
        char id[HEX_GLOVE_SOURCE_ID_CAPACITY];
        int rc = hex_glove_get_logical_source_id(glove, hand, id, sizeof id);
        if (rc == HEX_GLOVE_SOURCE_ID_OK)
            std::printf("source_id=%s frame=%u\n", id, frame.pose[hand].frame_sequence);
        // rc=0 时保留“来源待确认”，不要沿用上一条连接的编号。
    }
}
```

## Python 与现场自检

在包根目录可使用随包 Python 辅助函数。这里的 `lib` 是已加载的 `ctypes.CDLL`，`glove` 是已有业务会话的句柄。Python 自行分配缓冲区，结果为 `(状态码, 字符串或 None)`。

```python
from examples.source_id import get_hand_source_id

rc, source_id = get_hand_source_id(lib, glove, 0)
if rc == 1:
    print(source_id)  # 例如 001205-L
```

使用其他语言时，可在绑定层调用现有的 `hex_glove_get_device_id` 和 `hex_glove_get_wired_open_mask`，按同样的规则生成字符串。头文件辅助函数没有独立的动态库导出符号。

如需在独占端口上单独验证，先关闭业务程序，从 SDK 根目录运行：

```powershell
python examples/sdk_doctor/main.py --port COM3 --hand left --timeout 5 --json source-report.json
```

查看报告中的 `source_identity` 和 `mocap_fresh_seen_mask`。前者给出本次连接的接收器编码与左右逻辑编号，后者说明采样窗口内实际观测到了哪只手。若出现新帧但编号仍在等待，数据链路可以是正常的。无线接收器启动时会自动请求 ID；显式重发 `hex_glove_request_device_id` 会清掉旧的无线 ID 缓存并重新等待，因此不要在每次轮询时重发。

## 多台接收器同时工作

每台接收器使用独立的 glove 句柄。注册数据源时，将读到的六位编码与当前活动接收器逐一核对。两台不同的活动接收器若报告相同编码，应提示冲突并暂停按该编号合并数据。六位编码本身不能证明全局唯一。不要用 COM 号、硬件短码 `device_code` 或固定占位串冒充接收器编码。断开或换设备后，清掉应用缓存，等新连接的 ID 回复再绑定数据。

[函数参数手册](EXTERNAL_API_PARAMETERS.zh-CN.md) · [客户自检与故障定位](DEBUGGING.zh-CN.md)
