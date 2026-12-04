# 校准档案、板载包与 Q17 点表

在 PC 上归档完整的 `.hexprofile`，向容量为 30,000 字节的板端部署同次保存的 `.board.hxb`。SDK 负责在宿主文件系统生成这两个文件。实际写板使用项目配套的传输流程。

| 操作 | 成功条件 | 返回 0 时 |
| --- | --- | --- |
| `hex_mocap_profile_save(mocap, "user.hexprofile")` | 返回 1 时，同目录的 `user.hexprofile` 和 `user.board.hxb` 均已写完。新板包的总长度上限为 **29,999 字节**，含文件头和校验 | 目标成员已存在时使用新名称。首次保存若有效档案压缩后仍超限，完整档可能已经生成。先检查两个文件的存在性，再选择归档或重试 |
| `hex_partner_profile_save(partner)` | 向当前端口绑定的位置成对更新完整档和板包。返回 1 表示保存成功 | 查 `operation_error`、`last_error`。更新失败时尝试恢复旧档。若文件系统阻止回滚，请保留同目录隐藏的 `.<完整文件名>.sdk-saving`，检查其中的 `full.old` 和 `board.old` 后从副本恢复。首建失败且只留下完整档时，记录错误并保留原始数据 |
| `hex_mocap_profile_load(mocap, path)` 或 `hex_mocap_profile_import(mocap, bytes, size)` | 根据内容识别完整档或板包，验证后安装到当前会话。返回 1 后可查询其中已校准的手 | 核对来源、文件完整性、SDK 版本和返回值。新版仍能读取通过校验的旧板包，包括超过新写入长度上限的旧文件 |
| `hex_partner_profile_load(partner)` | 优先读取端口绑定的 `.hexprofile`。该文件缺失时依次查同名的 `.board.hxb`、`.lossless.hxb`、`.q17-runtime.hxb`、`.hxb` | 找到的首个候选若损坏，返回加载错误。显式加载时所有候选均缺失则返回未找到。用 `hex_partner_profile_path` 查询绑定的完整档路径 |

完整档保存历史测量和模型预览，适合长期归档。板包用于恢复运行模型。Q17 已采到的端点记录、分组与零位保留，历史闭合预览可在导入时重建。校核历史浮点值应使用同次保存的完整档。12.03 支持模式 3 和 4，12.04 还支持 M7 板包模式 5 和 6。模式由 SDK 根据数据选择。请先升级读板端 SDK，再部署新板包。

同一个文件可以保存不同型号的左右手。任一侧含有已标定的 M7 专项数据时，完整档使用 v35。板包模式号描述压缩方式，档案版本号描述内容格式，二者都不能代替逐手型号判断。选档时确认手侧、设备布局和相应骨架一致。

## 检查档案型号，补生成板包

在 SDK 根目录运行第一条命令，检查已有的完整档或板包。需要补生成板包时，第二条命令使用同一份完整档。把示例文件名换成实际路径，输出目录须已存在。

```sh
python examples/sdk_doctor/main.py --profile user.hexprofile --json -
python examples/sdk_doctor/main.py --profile user.hexprofile --board-out user.board.hxb
```

工具在临时会话做完整导入。看到 `PROFILE_OK` 后，核对 `profile.layouts` 中每只手的型号，例如 `[7,11]` 是左 M7、右 M11。现场只用一只手时，核对对应的一侧。生成板包还会执行编码和再次导入，成功报告 `BOARD_CREATED` 与字节数。已有同名输出会报错。新包写到本机磁盘，原档保留。

### 两个无会话接口

```c
int hex_mocap_profile_layouts(const void* buffer, uint32_t size, int32_t layouts[2]);
int hex_mocap_board_encode(const void* source, uint32_t size, void* output, uint32_t capacity);
```

**查型号。** 将完整文件读为二进制字节，`size` 为实际字节数。两种档案均可查询。返回 1 后读取 `layouts[0]` 左手、`layouts[1]` 右手，7 为 M7，11 为 M11，0 为该侧没有保存 R 参考。返回 0 表示查询失败，跳过整个输出。列举档案时可先用本接口筛选，以免逐个重建手势模型。选定档案后调用 `hex_mocap_profile_import` 完成校验。型号匹配只说明布局相符，使用前还需核对佩戴者与骨架。

**补生成板包。** 使用离线会话导入完整档，成功后将**同一份** `HXMPCR01` 字节传给编码器。预分配 29,999 字节。编码器验证封装、校验和及生成包的解码结果。检查有符号返回值，**只有大于 0 才能当作写出长度**。失败时输出缓冲区内容保持原样。

| 返回值 | 含义 | 操作 |
| --- | --- | --- |
| 1 至 29,999 | 编码成功，数值为实际字节数 | 仅写入前 n 字节，随后导入新板包复核 |
| -1 | 参数、完整档封装、长度或校验不合法 | 核对源是完整档且长度为 20 字节至 4 MiB。传入有效的输出地址。传 NULL 查询大小会返回 -1 |
| -2 | 未得到满足长度和回读校验要求的板包 | 保留完整档，核对 SDK 修订号。电脑端仍可使用已验证的完整档 |
| -3 | 板包已生成，输出缓冲区容量不足 | 使用 29,999 字节重试 |
| -4 | SDK 内部异常 | 保留原档，记录源长度、SHA-256、库版本和系统信息 |

Windows 原生文件接口支持 UTF-8 中文长路径。保存返回 0 时先确认采集已经结束、目录可写、目标文件名未被占用。只留下完整档时先检查该档，再尝试补生成板包。

双手 M11 档案常规压缩仍超限时，新编码器会尝试去除食指、中指 PIP 和 DIP 模型四元数中极小的非弯曲轴分量。原始传感器记录和完整档保留原值。重建的模型行程可能有微小差异。需要复核原始预览时使用完整档。

### C++ 从完整档生成板包

下面的函数接收完整档字节和实际长度，使用独立会话完成校验。成功返回的数组可由调用方保存到新文件。编码失败时，异常文本保留 SDK 的原始返回值。

```cpp
#include "hex_glove/hex_mocap_api.h"
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>

std::vector<uint8_t> rebuild_board(const void* full, uint32_t size) {
    std::unique_ptr<HexMocapSession, decltype(&hex_mocap_destroy)>
        offline(hex_mocap_create(nullptr), &hex_mocap_destroy);
    if (!offline || !hex_mocap_profile_import(offline.get(), full, size))
        throw std::runtime_error("Full profile validation failed");

    std::vector<uint8_t> board(29999);
    int n = hex_mocap_board_encode(full, size, board.data(), uint32_t(board.size()));
    if (n <= 0)
        throw std::runtime_error("hex_mocap_board_encode returned " + std::to_string(n));
    board.resize(n);
    if (!hex_mocap_profile_import(offline.get(), board.data(), uint32_t(n)))
        throw std::runtime_error("Board package validation failed");
    return board;
}
```

## 离线导出校准点表

将参数中的 `user.hexprofile` 换成自己的已完成 Q17 校准档，也可传入匹配的板包。下列命令从 SDK 根目录执行，使用 Python 标准库与当前平台的 SDK 动态库。

```powershell
python examples/calibration_points/export_calibration_points.py "接口文档/library/windows-x64-MSVC/HexaCercleGlove.dll" "user.hexprofile" "point-tables"
```

```sh
python3 examples/calibration_points/export_calibration_points.py "接口文档/library/linux-x64/libHexaCercleGlove.so" "user.board.hxb" "point-tables"
```

直接集成时，先加载档案，或使用已提交 Q17 校准的会话，再调用以下接口。

```c
int hex_mocap_profile_points_json(HexMocapHandle handle, char* output,
                                  uint32_t capacity, uint32_t* required_size);
```

1. 传 `NULL, 0, &required_size` 查询所需字节数。返回 1 后按该大小分配缓冲区，其中包括末尾 NUL。
2. 在同一会话状态下再次调用，返回 1 后用 UTF-8 读取 JSON。写磁盘时写入前 `required_size - 1` 个字节。
3. 缓冲区不足时返回 0，并报告所需容量。若大小查询就返回 0，先检查句柄与输出长度指针，再确认已有 Q17 端点。正在采样、七步暂停待重试或只有旧版轨迹时均可能出现这一结果。

新建 M7 单掐时，`claw` 为实采观测，`pinch`、`travel` 为空。M11 和旧 M7 双端模型保留捏、掐两组样本，拟合后 `travel` 有 15 个内部节点。[M7 和 M11 校准步骤](Q17.zh-CN.md)

JSON 适合查看和分析，恢复校准时使用原始二进制档案。字段、单位与点位坐标见[点表字段说明](CALIBRATION_POINTS.md)。连接、状态码和诊断报告见[客户自检](DEBUGGING.zh-CN.md)。
