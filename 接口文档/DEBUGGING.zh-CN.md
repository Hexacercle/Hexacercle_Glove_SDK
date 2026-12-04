# 客户自检与故障定位

第一次接入，先确定问题发生在加载库、打开端口、接收数据还是骨骼求解。已有应用偶发失败，应先在出错进程中记录返回值和状态。独立运行的自检工具会创建自己的会话，无法读取另一个进程上一次调用的错误。

## 第一步　不接设备，检查 SDK 安装

在**同时包含 `examples` 与 `接口文档/library` 的 SDK 根目录**运行以下命令。Windows 用 x64 Python 3.9 或以上，GNU/Linux 用与随包库架构匹配的 Python 3.9 或以上。工具仅使用标准库。

```sh
python examples/sdk_doctor/main.py
```

GNU/Linux 可将命令中的 `python` 换为 `python3`。默认从包内加载动态库，无端口参数时不会枚举或打开设备。工具检查 ABI 字段、句柄创建和快照读写。新会话第一次读取没有缓存的快照，预期得到 external 错误 **6**；随后捕获空快照再读应成功。最终的 `OFFLINE_OK` 表示这条软件路径通过。

若库无法加载或缺少符号，先看报告的库路径、进程位数和平台。确保依赖与主库来自同一个目录。判断两台机器是否使用同一份主库，可以比较报告的 `library_sha256`。12.04 R3 的 `abi.stability_revision` 为 `2026120403`。离线检查要求型号查询和板包编码两个新导出，缺少任一个会报告 CHECK_FAILED。基础 ABI 版本相同的库也可能有不同修订号。自检还会检查 `hex_mocap_profile_points_json` 导出，并在没有 Q17 数据的离线会话上验证其返回值。应用若加载了另一份 DLL 或 SO，可用 `--lib` 指向**应用实际使用的文件**复查。

```powershell
python examples/sdk_doctor/main.py --lib "接口文档/library/windows-x64/HexaCercleGlove.dll"
```

## 第二步　只打开要测的端口，观察五秒

先关闭正在独占该端口的上位机、串口终端或示例，再运行一条符合接线方式的命令。单接收器使用 `--port`；两根直连线按实际手侧提供两个不同的端口。工具会执行 SDK 的正常启动流程、短时接收和断开，不发设备关机命令，不执行标定，也不加载或写入个人档案。

```powershell
python examples/sdk_doctor/main.py --port COM3 --hand left --timeout 5 --json receiver-report.json
```

```sh
python3 examples/sdk_doctor/main.py --left-port /dev/ttyUSB0 --right-port /dev/ttyUSB1 --hand both --timeout 5 --json wired-report.json
```

将示例端口替换为设备的实际端口。`--timeout` 从端口成功打开后开始计时。`--hand` 默认 `any`；指定 `both` 时，两只手在窗口内各自至少产生过一次新输入即可，不要求同一轮到达。`--json` 只创建新文件，重测请换文件名；`--json -` 将单个 JSON 对象写到标准输出。Windows 可查看 `$LASTEXITCODE`，Linux 可查看 `$?`。只有当前进程负责测试端口时才运行在线命令。

| 工具输出 | 说明 | 接下来检查 |
| --- | --- | --- |
| 0 · `PROFILE_OK` | 档案已通过临时会话的完整导入 | 核对左右手布局和目标模型 |
| 0 · `BOARD_CREATED` | 补生成的板包通过导入并已写到新文件 | 核对路径、字节数及读取端版本 |
| 0 · `OFFLINE_OK` | 库与离线快照检查通过 | 使用实际端口验证输入 |
| 0 · `FRESH_INPUT` | 观测窗口内有目标手的新输入 | 需要渲染或角度时，在业务应用中继续按手检查跟踪位、模型和角度零位。这个结果不保证持续帧率 |
| 1 · `OPEN_FAILED` | 打开指定端口失败 | 记录 `failed_call`、`open_error.stage` 和 `platform_code`。双有线还看 `open_error.hand`（0 左、1 右、−1 未定位到单侧）。[查打开阶段及处理动作](STATUS_CODES.zh-CN.md) |
| 1 · `CHECK_FAILED` | 加载、ABI 或 SDK 调用失败 | 先读 `hint`，再查库路径或 `failed_call`、`external_error`。报告文件写入失败也会单独提示并退出 1 |
| 2 · 命令用法错误 | 参数组合无效，或采样时长不在范围内 | 用 `--help` 核对用法。不会开始采样 |
| 3 · `NO_RX_BYTES` | 端口已打开，观测期间接收字节没有增加 | 核对端口对应的设备、线缆和供电 |
| 3 · `NO_PROTOCOL_FRAMES` | 收到字节，协议帧计数没有增加 | 核对设备类型与串口配置，观察 `framing_errors` 增量 |
| 3 · `NO_FRESH_HAND` | 能成帧，尚未观测到手部新输入 | 查看四组旋转包增量；只有管理或状态包时也可能有协议帧 |
| 3 · `HAND_MISSING` | 有手产生新输入，但未满足所选手位 | 核对手侧、配对和双有线端口顺序，单手部署用 `--hand left` 或 `right` |

读报告时，`receive_delta` 是打开后两个采样点间的增量，`receive_total` 是累计值。`mocap_fresh_seen_mask` 是本窗口内求解层见过新输入的手位。`tracked_seen_mask` 和 `angle_valid_seen_mask` 是窗口内曾出现过的有效位，不能证明最后一帧仍然有效。自检不安装客户模型或角度零位，后两项可以为 0。`last_fresh_seconds_from_start` 按左、右手给出最后一次新输入相对采样开始的秒数，未出现为 `null`。校验不匹配计数增加可以作为链路线索，单凭该数字无法算出丢帧率。

## 有数据，但不知道来自哪只手

在线自检的 `source_identity` 给出接收器编码和 `-L`、`-R` 两个逻辑编号。结合 `mocap_fresh_seen_mask` 确认现场有数据的手。ID 暂未返回和手部没有新帧是两个独立现象。多设备同码、双有线和重连时的处理见[数据来源编号](SOURCE_ID.zh-CN.md)。

## 在自己的应用中保留第一次失败

| 客户看到的现象 | 在同一业务线程上立即取证 | 如何决定下一步 |
| --- | --- | --- |
| `connect=1`，一直没有骨骼 | 每轮 `tick` 后读 partner 的 `phase`、`operation_sequence/kind/state/error`、按手的 `fresh_hand_mask`；把事件读到返回 2 为止 | 等待数据时继续 tick。若进入重试或失败阶段，先看打开阶段和系统码。只对目标手的有效位做判断 |
| `hex_external_start` 返回 0 | 先取 external 错误；若为 3，再读同一 glove 的打开阶段和平台码 | 例：在 Windows 上 `external=3, stage=2, platform_code=2` 表示系统打开端口时找不到文件，应先核对 COM 号。相同数字在不同字段含义不同 |
| 快照能读，但模型不动 | 同一轮记录 `mocap_status`、快照的 `fresh_hand_mask/tracked_hand_mask` 和目标节点的 `pose[hand].tracked_mask` | 有输入却没有跟踪节点时，检查目标手的骨架定义、档案和 R。静止预览可有 `valid_mask`。没有有效角度时不要把数组中的零当测量值 |
| R 启动失败、长时间未完成或已失败 | 记录请求手位、时长、`RCaptureInfo.state/progress`、`RCaptureDiagnostic.attempt/stage/reason/failed_hand/samples/inliers` | 启动被 partner 前置条件拒绝时，底层可能没有新尝试。先核对操作结果和 attempt，再依据原因调整佩戴、稳定姿态或检查模型。重试前保存诊断 |

例如，现有 C++ 应用可以在 `hex_external_start` 的失败分支直接打印这三项证据，再进入自己的重试或清理逻辑：

```cpp
#include "hex_glove/hex_external_api.h"
#include <cstdio>

// external 和 glove 属于同一个会话。
bool open_receiver(HexExternalHandle external, HexGloveHandle glove, const char* port) {
    if (hex_external_start(external, port)) return true;
    HexExternalErrorInfo e{};
    e.struct_size = sizeof(e);
    if (hex_external_get_last_error(external, &e)) {
        std::fprintf(stderr, "hex_external_start rc=0 external=%u %s\n", e.code, e.message_utf8);
        if (e.code == HEX_EXTERNAL_PORT_OPEN_FAILED) {
            uint32_t stage{}, platform_code{};
            if (hex_glove_get_last_open_error(glove, &stage, &platform_code))
                std::fprintf(stderr, "port=%s stage=%u platform_code=%u\n", port, stage, platform_code);
        }
    }
    return false;
}
```

使用 partner 的应用在断开前保存最后状态；`disconnect` 会产生新的操作记录。事件及 R 诊断的完整示例见 [partner_workflow](../examples/partner_workflow/main.cpp)。Android 端应在自己的 USB Host / JNI 进程中采集上述证据，并记录授权和回调层错误，见 [Android 真机排障](ANDROID_INTEGRATION.zh-CN.md)。

## 需要技术支持时

保留自检 JSON、本次调用的函数名和返回值、连接方式、目标手、最后一次成功到首次异常之间的事件和复现步骤。报告保存在本机，不会自动上传。分享前检查库路径、端口路径等是否含用户名、设备编号或其他不便披露的信息，无需附上个人档案或完整动作数据。

[完整状态码与处理建议](STATUS_CODES.zh-CN.md) · [函数参数手册](EXTERNAL_API_PARAMETERS.zh-CN.md) · [SDK 自检工具源码](../examples/sdk_doctor/main.py)

## 个人档案打不开、板包缺失或双手采集停住

先在 SDK 根目录用下面的命令检查实际使用的档案。省略端口参数。检查板包时将文件名改为 `user.board.hxb`。检查过程只在本机临时会话中加载档案。

```sh
python examples/sdk_doctor/main.py --profile user.hexprofile --json -
```

| 报告或现象 | 排查步骤 |
| --- | --- |
| 找不到 `hex_mocap_profile_layouts` 或 `hex_mocap_board_encode` | 看 `library` 与 `library_sha256`。将 `--lib` 指向应用使用的主库，核对修订号 `2026120403` |
| `profile.layouts` 中一侧为 0 | 该档没有保存该侧 R 参考。对照当前在线手侧，单手使用时以所需侧为准 |
| 型号能读，`profile.import_return=0` | 完整导入失败。比较 `profile.sha256`、文件大小和原始档案，核对来源软件版本与模型 |
| 保存返回 0，只看到完整档 | 保留该档。先确认 `PROFILE_OK`，再按下方命令补包。失败时看 `hint` 和 `profile.board_encode_return` |
| 双手对指一侧进度停住 | 读取该侧端点 `pending_mask` 的 `0x4000` 位。置位时按另一手的提示操作，查看另一手的新帧位和样本数 |
| Windows 中文目录保存失败 | 检查目录存在、可写，完整档和板包目标未被占用。检查上次保存是否有待恢复的 `.sdk-saving` 文件夹 |
| 对指采集失败且七步 `pending_mask & 0x0800` 非零 | 已超时。先看七步 `state` 和失败侧，再检查该手新帧、样本数、稳定窗口和更新间隔。恢复输入后重试当前指 |

第 4–7 步对指采集用主机单调时钟监测超时。常见阈值为 10 秒无新输入、25 秒无有效进展或本次采集达到 120 秒。慢速回放、断点调试或阻塞更新线程都可能触发超时。捏合后等另一手或提前准备完毕的一侧会暂停停滞计时，仍需保持输入。小指另有尝试时限和标准动作回退。以七步状态为准，记录等待位 `0x4000` 和超时位 `0x0800` 时同时注明读取的是哪个结构。

明确要生成新文件时执行以下命令。输出需以 `.board.hxb` 结尾，指定一个尚未使用的文件名。报告文件另取名。若报告写入失败，先检查板包是否已经生成，再决定是否重试。

```sh
python examples/sdk_doctor/main.py --profile user.hexprofile --board-out user.board.hxb --json -
```

编码返回负值时保留完整档，根据[返回码说明](PROFILE_FILES.zh-CN.md)处理。Linux 生成新文件要求目标文件系统支持硬链接，可在本机磁盘生成后再复制。双手等待期间的操作见[校准步骤](Q17.zh-CN.md)。

## 骨骼或校准点表有问题

| 现象 | 如何定位 |
| --- | --- |
| `get_frame=1`，骨骼仍静止 | 对同一手比较相邻两次的 `timestamp_ms` 和 `frame_sequence`，核对本轮 `fresh_hand_mask`。节点只有 `valid_mask` 时可能是静止模型，需查 `tracked_mask` 和 R 状态 |
| 已有姿态，角度全为 0 | 骨骼四元数可独立读取。需要 15 个角度时，伸直手指后调用 `hex_external_calibrate_angles`，检查 `angle_valid_mask` |
| 姿态导出只有一手或没有文件 | 使用新目录。看日志的 `online`、`fresh`、`R` 和 `nodes_L/nodes_R`。先打开所需手套，再开始采样。双有线串口按左、右顺序传入。无档时保持平掌伸直，等 R 完成 |
| M7 校准卡在等待捏合或中间行程 | 新建 M7 以掐合完成位 2 为准，单掐点表中 `pinch=[]`、`travel=[]` 正常。M11 双端完成位为 3。分别查两手的布局、phase、完成位和样本数 |
| 新板包在旧主机上加载返回 0 | 对照两端实际库的修订号。M7 模式 5/6 需要支持新格式的解码器。保留完整档做对照，核对复制前后的文件长度和 SHA-256 |

对应的操作步骤见[骨骼与四元数](12.04说明文档.md)、[按型号采集端点](Q17.zh-CN.md)和[档案保存及恢复](PROFILE_FILES.zh-CN.md)。
