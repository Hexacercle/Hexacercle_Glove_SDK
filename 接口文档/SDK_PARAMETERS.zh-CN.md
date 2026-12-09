# 147 项公开 C 接口 · 参数、返回值与调用状态

参数方向以调用方为参照。结构含 struct_size 时，先清零、再写入该类型实际字节数。对使用 version 的输入，优先使用该类型的初始化函数，或按头文件要求填写。以下返回值沿用原生 ABI。状态数字及位掩码见[业务状态字典](SDK_STATUS.zh-CN.md)。

## 按功能查找

- [自适应滤波与稳定性 · 5 项](#m-hex_adaptive_filter_api)
- [关节角度 · 4 项](#m-hex_angles_api)
- [动画导入、播放与导出 · 15 项](#m-hex_animation_api)
- [关节联动 · 3 项](#m-hex_articulation_api)
- [校准策略 · 2 项](#m-hex_calibration_policy_api)
- [接收器与硬件校准 · 3 项](#m-hex_device_workflow_api)
- [显示滤波 · 2 项](#m-hex_display_filter_api)
- [原始手套与设备 · 7 项](#m-hex_glove_api)
- [动捕、模型与校准 · 42 项](#m-hex_mocap_api)
- [连接、事件与流控制 · 11 项](#m-hex_partner_api)
- [解算流程与角度读数 · 11 项](#m-hex_pipeline_api)
- [压力数据 · 3 项](#m-hex_pressure_api)
- [压力连接 · 6 项](#m-hex_pressure_connection_api)
- [录制、回放与广播 · 21 项](#m-hex_recording_api)
- [设备命令与运行策略 · 6 项](#m-hex_runtime_api)
- [防穿模 · 2 项](#m-hex_self_collision_api)
- [输出时间同步 · 4 项](#m-mocap_output_sync)

<a id="m-hex_adaptive_filter_api"></a>
## 自适应滤波与稳定性

[声明头文件](library/include/hex_glove/hex_adaptive_filter_api.h)

[hex_mocap_get_adaptive_filter_config](#hex_mocap_get_adaptive_filter_config) · [hex_mocap_get_micro_jitter_config](#hex_mocap_get_micro_jitter_config) · [hex_mocap_get_stability_revision](#hex_mocap_get_stability_revision) · [hex_mocap_set_adaptive_filter_config](#hex_mocap_set_adaptive_filter_config) · [hex_mocap_set_micro_jitter_config](#hex_mocap_set_micro_jitter_config)

<a id="hex_mocap_get_adaptive_filter_config"></a>
### `hex_mocap_get_adaptive_filter_config`

读取自适应滤波。

```c
int hex_mocap_get_adaptive_filter_config(HexMocapHandle handle,HexMocapAdaptiveFilterConfig* config);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `handle` | `HexMocapHandle` | 输入 | 动捕句柄，由调用者持有。 |
| `config` | `HexMocapAdaptiveFilterConfig*` | 输出 | 动态滤波的模式和阈值。调用前为带 struct_size 的结构填写 sizeof(*config)；成功后读取。 |

**返回值**　1 表示操作成功，0 表示操作失败。调用失败时不要使用本次输出。

**状态判读**　本次调用的结果由上列返回值表示。

<a id="hex_mocap_get_micro_jitter_config"></a>
### `hex_mocap_get_micro_jitter_config`

读取微抖抑制。

```c
int hex_mocap_get_micro_jitter_config(HexMocapHandle handle,HexMocapMicroJitterConfig* config);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `handle` | `HexMocapHandle` | 输入 | 动捕句柄，由调用者持有。 |
| `config` | `HexMocapMicroJitterConfig*` | 输出 | 微抖动抑制参数。调用前为带 struct_size 的结构填写 sizeof(*config)；成功后读取。 |

**返回值**　1 表示操作成功，0 表示操作失败。调用失败时不要使用本次输出。

**状态判读**　本次调用的结果由上列返回值表示。

<a id="hex_mocap_get_stability_revision"></a>
### `hex_mocap_get_stability_revision`

读取稳像算法修订号。

```c
uint32_t hex_mocap_get_stability_revision(void);
```

无参数。

**返回值**　直接返回当前稳定性算法的无符号修订号，本版为 2026120403。

**状态判读**　直接读取无符号修订号，本版为 2026120403。

<a id="hex_mocap_set_adaptive_filter_config"></a>
### `hex_mocap_set_adaptive_filter_config`

设置自适应滤波。

```c
int hex_mocap_set_adaptive_filter_config(HexMocapHandle handle,const HexMocapAdaptiveFilterConfig* config);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `handle` | `HexMocapHandle` | 输入 | 动捕句柄，由调用者持有。 |
| `config` | `const HexMocapAdaptiveFilterConfig*` | 输入 | 动态滤波的模式和阈值。传入已初始化、与本版布局一致的数据。 |

**返回值**　1 表示操作成功，0 表示操作失败。

**状态判读**　设置结果由本次返回值表示，可调用 `hex_mocap_get_adaptive_filter_config` 读回生效配置。

<a id="hex_mocap_set_micro_jitter_config"></a>
### `hex_mocap_set_micro_jitter_config`

设置微抖抑制。

```c
int hex_mocap_set_micro_jitter_config(HexMocapHandle handle,const HexMocapMicroJitterConfig* config);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `handle` | `HexMocapHandle` | 输入 | 动捕句柄，由调用者持有。 |
| `config` | `const HexMocapMicroJitterConfig*` | 输入 | 微抖动抑制参数。传入已初始化、与本版布局一致的数据。 |

**返回值**　1 表示操作成功，0 表示操作失败。

**状态判读**　设置结果由本次返回值表示，可调用 `hex_mocap_get_micro_jitter_config` 读回生效配置。

<a id="m-hex_angles_api"></a>
## 关节角度

[声明头文件](library/include/hex_glove/hex_angles_api.h)

[hex_angle_hub_calibrate](#hex_angle_hub_calibrate) · [hex_angle_hub_config_init](#hex_angle_hub_config_init) · [hex_angle_hub_state_init](#hex_angle_hub_state_init) · [hex_angle_hub_update](#hex_angle_hub_update)

<a id="hex_angle_hub_calibrate"></a>
### `hex_angle_hub_calibrate`

标定关节角参考。

```c
int hex_angle_hub_calibrate(const HexAngleHubConfig* config, HexAngleHubState* state, const HexMocapDisplayPose* pose, const HexMocapVec3* camera_forward);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `config` | `const HexAngleHubConfig*` | 输入 | 21 节点角度计算配置。传入已初始化、与本版布局一致的数据。 |
| `state` | `HexAngleHubState*` | 输入/输出 | 中立旋转、校准标志和角度计算缓存。沿用已初始化的状态实例，更新后读取并留给下一次调用。 |
| `pose` | `const HexMocapDisplayPose*` | 输入 | 21 节点局部与世界姿态，读取前检查 valid_mask / tracked_mask。传入已初始化、与本版布局一致的数据。 |
| `camera_forward` | `const HexMocapVec3*` | 输入 | 可选的世界坐标相机前向量。NULL 表示未提供相机方向。 |

**返回值**　1 表示操作成功，0 表示操作失败。

**状态判读**　结合输出的 calibrated 和 valid_mask 判断已校准和有效的数据。位索引以相应输出结构的定义为准。

<a id="hex_angle_hub_config_init"></a>
### `hex_angle_hub_config_init`

初始化关节角汇总配置。

```c
int hex_angle_hub_config_init(HexAngleHubConfig* config);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `config` | `HexAngleHubConfig*` | 输出 | 21 节点角度计算配置。调用前为带 struct_size 的结构填写 sizeof(*config)；成功后读取。 |

**返回值**　1 表示操作成功，0 表示操作失败。

**状态判读**　本次调用的结果由上列返回值表示。

<a id="hex_angle_hub_state_init"></a>
### `hex_angle_hub_state_init`

初始化关节角汇总状态。

```c
int hex_angle_hub_state_init(HexAngleHubState* state);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `state` | `HexAngleHubState*` | 输出 | 中立旋转、校准标志和角度计算缓存。调用前为带 struct_size 的结构填写 sizeof(*state)；成功后读取。 |

**返回值**　1 表示操作成功，0 表示操作失败。

**状态判读**　本次调用的结果由上列返回值表示。

<a id="hex_angle_hub_update"></a>
### `hex_angle_hub_update`

更新关节角汇总。

```c
int hex_angle_hub_update(const HexAngleHubConfig* config, HexAngleHubState* state, const HexMocapDisplayPose* pose, float dt_seconds, const HexMocapVec3* camera_forward, const HexMocapVec3* nail_world_normal);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `config` | `const HexAngleHubConfig*` | 输入 | 21 节点角度计算配置。传入已初始化、与本版布局一致的数据。 |
| `state` | `HexAngleHubState*` | 输入/输出 | 中立旋转、校准标志和角度计算缓存。沿用已初始化的状态实例，更新后读取并留给下一次调用。 |
| `pose` | `const HexMocapDisplayPose*` | 输入 | 21 节点局部与世界姿态，读取前检查 valid_mask / tracked_mask。传入已初始化、与本版布局一致的数据。 |
| `dt_seconds` | `float` | 输入 | 相邻更新间隔，单位秒，有限值 0–10。 |
| `camera_forward` | `const HexMocapVec3*` | 输入 | 可选的世界坐标相机前向量。NULL 表示未提供相机方向。 |
| `nail_world_normal` | `const HexMocapVec3*` | 输入 | 可选的世界坐标指甲法向量；无该观测时传 NULL。 |

**返回值**　1 表示操作成功，0 表示操作失败。

**状态判读**　结合输出的 calibrated 和 valid_mask 判断已校准和有效的数据。位索引以相应输出结构的定义为准。

<a id="m-hex_animation_api"></a>
## 动画导入、播放与导出

[声明头文件](library/include/hex_glove/hex_animation_api.h)

[hex_animation_close](#hex_animation_close) · [hex_animation_export_bvh](#hex_animation_export_bvh) · [hex_animation_export_csv](#hex_animation_export_csv) · [hex_animation_export_fbx](#hex_animation_export_fbx) · [hex_animation_export_json](#hex_animation_export_json) · [hex_animation_from_recording](#hex_animation_from_recording) · [hex_animation_get_display_pose](#hex_animation_get_display_pose) · [hex_animation_get_info](#hex_animation_get_info) · [hex_animation_get_state](#hex_animation_get_state) · [hex_animation_open](#hex_animation_open) · [hex_animation_pause](#hex_animation_pause) · [hex_animation_play](#hex_animation_play) · [hex_animation_seek_time](#hex_animation_seek_time) · [hex_animation_set_speed](#hex_animation_set_speed) · [hex_animation_tick](#hex_animation_tick)

<a id="hex_animation_close"></a>
### `hex_animation_close`

关闭动画并释放资源。

```c
void hex_animation_close(HexAnimationHandle clip);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `clip` | `HexAnimationHandle` | 输入 | 动画片段句柄，由调用者持有。调用后该句柄失效。 |

**返回值**　void，无返回值。

**状态判读**　释放完成后停用该句柄；该函数没有后续可查询的句柄状态。

<a id="hex_animation_export_bvh"></a>
### `hex_animation_export_bvh`

导出 BVH 层级动画。

```c
int hex_animation_export_bvh(HexAnimationHandle clip,const char* path_utf8,int blender,int timestamp_column);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `clip` | `HexAnimationHandle` | 输入 | 动画片段句柄，由调用者持有。 |
| `path_utf8` | `const char*` | 输入 | 目标文件路径，UTF-8 且以 NUL 结尾。 |
| `blender` | `int` | 输入 | 0 常规 BVH 导出、1 应用 Blender 轴转换。 |
| `timestamp_column` | `int` | 输入 | 0 省略额外时间列、1 追加原始 UTC 时间列。 |

**返回值**　1 表示操作成功，0 表示操作失败。

**状态判读**　文件或导出调用失败时读取 hex_recording_get_last_error。播放状态由对应的 get_state 返回，playing / ended / loop 分别表示播放、到达结尾和循环。[播放字段](SDK_STATUS.zh-CN.md#playback)。

<a id="hex_animation_export_csv"></a>
### `hex_animation_export_csv`

导出动画 CSV。

```c
int hex_animation_export_csv(HexAnimationHandle clip,const char* path_utf8,uint32_t space);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `clip` | `HexAnimationHandle` | 输入 | 动画片段句柄，由调用者持有。 |
| `path_utf8` | `const char*` | 输入 | 目标文件路径，UTF-8 且以 NUL 结尾。 |
| `space` | `uint32_t` | 输入 | CSV 写出空间，0 节点局部、2 手掌局部。 |

**返回值**　1 表示操作成功，0 表示操作失败。

**状态判读**　文件或导出调用失败时读取 hex_recording_get_last_error。播放状态由对应的 get_state 返回，playing / ended / loop 分别表示播放、到达结尾和循环。[播放字段](SDK_STATUS.zh-CN.md#playback)。

<a id="hex_animation_export_fbx"></a>
### `hex_animation_export_fbx`

导出 FBX 动画。

```c
int hex_animation_export_fbx(HexAnimationHandle clip,const char* path_utf8);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `clip` | `HexAnimationHandle` | 输入 | 动画片段句柄，由调用者持有。 |
| `path_utf8` | `const char*` | 输入 | 目标文件路径，UTF-8 且以 NUL 结尾。 |

**返回值**　1 表示操作成功，0 表示操作失败。

**状态判读**　文件或导出调用失败时读取 hex_recording_get_last_error。播放状态由对应的 get_state 返回，playing / ended / loop 分别表示播放、到达结尾和循环。[播放字段](SDK_STATUS.zh-CN.md#playback)。

<a id="hex_animation_export_json"></a>
### `hex_animation_export_json`

导出动画 JSON。

```c
int hex_animation_export_json(HexAnimationHandle clip,const char* path_utf8);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `clip` | `HexAnimationHandle` | 输入 | 动画片段句柄，由调用者持有。 |
| `path_utf8` | `const char*` | 输入 | 目标文件路径，UTF-8 且以 NUL 结尾。 |

**返回值**　1 表示操作成功，0 表示操作失败。

**状态判读**　文件或导出调用失败时读取 hex_recording_get_last_error。播放状态由对应的 get_state 返回，playing / ended / loop 分别表示播放、到达结尾和循环。[播放字段](SDK_STATUS.zh-CN.md#playback)。

<a id="hex_animation_from_recording"></a>
### `hex_animation_from_recording`

从 HXR 录制创建动画。

```c
HexAnimationHandle hex_animation_from_recording(HexReplayHandle replay);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `replay` | `HexReplayHandle` | 输入 | 回放句柄，由调用者持有。 |

**返回值**　非空为新句柄。NULL 表示未创建，检查传入配置、资源或文件。成功后须释放句柄。

**状态判读**　文件或导出调用失败时读取 hex_recording_get_last_error。播放状态由对应的 get_state 返回，playing / ended / loop 分别表示播放、到达结尾和循环。[播放字段](SDK_STATUS.zh-CN.md#playback)。

<a id="hex_animation_get_display_pose"></a>
### `hex_animation_get_display_pose`

读取动画的手部显示姿态。

```c
int hex_animation_get_display_pose(HexAnimationHandle clip,uint64_t index,int hand,HexMocapDisplayPose* pose);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `clip` | `HexAnimationHandle` | 输入 | 动画片段句柄，由调用者持有。 |
| `index` | `uint64_t` | 输入 | 从 0 开始的帧索引，须小于该文件的 frame_count。 |
| `hand` | `int` | 输入 | 手侧，0 左手、1 右手。 |
| `pose` | `HexMocapDisplayPose*` | 输出 | 21 节点局部与世界姿态，读取前检查 valid_mask / tracked_mask。调用前为带 struct_size 的结构填写 sizeof(*pose)；成功后读取。 |

**返回值**　1 表示操作成功，0 表示操作失败。调用失败时不要使用本次输出。

**状态判读**　valid_mask 按 21 个显示节点置位。实时数据用 tracked_mask 判断跟踪，缓存读取成功也要核对时间戳。

<a id="hex_animation_get_info"></a>
### `hex_animation_get_info`

读取动画长度、帧数和骨骼数。

```c
int hex_animation_get_info(HexAnimationHandle clip,HexAnimationInfo* info);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `clip` | `HexAnimationHandle` | 输入 | 动画片段句柄，由调用者持有。 |
| `info` | `HexAnimationInfo*` | 输出 | 骨骼数、帧数、源空间和以秒表示的时长。调用前为带 struct_size 的结构填写 sizeof(*info)；成功后读取。 |

**返回值**　1 表示操作成功，0 表示操作失败。调用失败时不要使用本次输出。

**状态判读**　文件或导出调用失败时读取 hex_recording_get_last_error。播放状态由对应的 get_state 返回，playing / ended / loop 分别表示播放、到达结尾和循环。[播放字段](SDK_STATUS.zh-CN.md#playback)。

<a id="hex_animation_get_state"></a>
### `hex_animation_get_state`

读取动画播放头。

```c
int hex_animation_get_state(HexAnimationHandle clip,HexReplayState* state);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `clip` | `HexAnimationHandle` | 输入 | 动画片段句柄，由调用者持有。 |
| `state` | `HexReplayState*` | 输出 | 播放位置 position_ms、帧索引、倍速及 playing / ended / loop。调用前为带 struct_size 的结构填写 sizeof(*state)；成功后读取。 |

**返回值**　1 表示操作成功，0 表示操作失败。调用失败时不要使用本次输出。

**状态判读**　文件或导出调用失败时读取 hex_recording_get_last_error。播放状态由对应的 get_state 返回，playing / ended / loop 分别表示播放、到达结尾和循环。[播放字段](SDK_STATUS.zh-CN.md#playback)。

<a id="hex_animation_open"></a>
### `hex_animation_open`

打开动画文件。

```c
HexAnimationHandle hex_animation_open(const char* path_utf8,uint32_t format,uint32_t json_space);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `path_utf8` | `const char*` | 输入 | 要读取的文件路径，UTF-8 且以 NUL 结尾。 |
| `format` | `uint32_t` | 输入 | 0 按扩展名判断、1 Unity JSON、2 Unity CSV。 |
| `json_space` | `uint32_t` | 输入 | JSON 输入变换空间，0 局部、1 世界；CSV 也应传 0 或 1。 |

**返回值**　非空为新句柄。NULL 表示未创建，检查传入配置、资源或文件。成功后须释放句柄。

**状态判读**　文件或导出调用失败时读取 hex_recording_get_last_error。播放状态由对应的 get_state 返回，playing / ended / loop 分别表示播放、到达结尾和循环。[播放字段](SDK_STATUS.zh-CN.md#playback)。

<a id="hex_animation_pause"></a>
### `hex_animation_pause`

暂停动画。

```c
int hex_animation_pause(HexAnimationHandle clip);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `clip` | `HexAnimationHandle` | 输入 | 动画片段句柄，由调用者持有。 |

**返回值**　1 表示操作成功，0 表示操作失败。

**状态判读**　文件或导出调用失败时读取 hex_recording_get_last_error。播放状态由对应的 get_state 返回，playing / ended / loop 分别表示播放、到达结尾和循环。[播放字段](SDK_STATUS.zh-CN.md#playback)。

<a id="hex_animation_play"></a>
### `hex_animation_play`

开始或继续播放动画。

```c
int hex_animation_play(HexAnimationHandle clip,int loop);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `clip` | `HexAnimationHandle` | 输入 | 动画片段句柄，由调用者持有。 |
| `loop` | `int` | 输入 | 0 单次播放、1 循环播放。 |

**返回值**　1 表示操作成功，0 表示操作失败。

**状态判读**　文件或导出调用失败时读取 hex_recording_get_last_error。播放状态由对应的 get_state 返回，playing / ended / loop 分别表示播放、到达结尾和循环。[播放字段](SDK_STATUS.zh-CN.md#playback)。

<a id="hex_animation_seek_time"></a>
### `hex_animation_seek_time`

按时间定位动画。

```c
int hex_animation_seek_time(HexAnimationHandle clip,double seconds);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `clip` | `HexAnimationHandle` | 输入 | 动画片段句柄，由调用者持有。 |
| `seconds` | `double` | 输入 | 动画片段内的位置，单位秒。 |

**返回值**　1 表示操作成功，0 表示操作失败。

**状态判读**　文件或导出调用失败时读取 hex_recording_get_last_error。播放状态由对应的 get_state 返回，playing / ended / loop 分别表示播放、到达结尾和循环。[播放字段](SDK_STATUS.zh-CN.md#playback)。

<a id="hex_animation_set_speed"></a>
### `hex_animation_set_speed`

设置动画播放倍率。

```c
int hex_animation_set_speed(HexAnimationHandle clip,double speed);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `clip` | `HexAnimationHandle` | 输入 | 动画片段句柄，由调用者持有。 |
| `speed` | `double` | 输入 | 播放倍速，有限值 0.05–16，1 为原速。 |

**返回值**　1 表示操作成功，0 表示操作失败。

**状态判读**　文件或导出调用失败时读取 hex_recording_get_last_error。播放状态由对应的 get_state 返回，playing / ended / loop 分别表示播放、到达结尾和循环。[播放字段](SDK_STATUS.zh-CN.md#playback)。

<a id="hex_animation_tick"></a>
### `hex_animation_tick`

推进动画播放头并返回当前帧。

```c
int hex_animation_tick(HexAnimationHandle clip,double elapsed_seconds,HexAnimationFrameInfo* frame);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `clip` | `HexAnimationHandle` | 输入 | 动画片段句柄，由调用者持有。 |
| `elapsed_seconds` | `double` | 输入 | 从上次推进以来的秒数，有限值 0–3600。 |
| `frame` | `HexAnimationFrameInfo*` | 输出 | 动画帧索引、片段内秒数和原始 UTC 毫秒时间。调用前为带 struct_size 的结构填写 sizeof(*frame)；成功后读取。 |

**返回值**　1 表示操作成功，0 表示操作失败。

**状态判读**　文件或导出调用失败时读取 hex_recording_get_last_error。播放状态由对应的 get_state 返回，playing / ended / loop 分别表示播放、到达结尾和循环。[播放字段](SDK_STATUS.zh-CN.md#playback)。

<a id="m-hex_articulation_api"></a>
## 关节联动

[声明头文件](library/include/hex_glove/hex_articulation_api.h)

[hex_mocap_articulation_config_init](#hex_mocap_articulation_config_init) · [hex_mocap_get_articulation_config](#hex_mocap_get_articulation_config) · [hex_mocap_set_articulation_config](#hex_mocap_set_articulation_config)

<a id="hex_mocap_articulation_config_init"></a>
### `hex_mocap_articulation_config_init`

初始化解剖关节配置。

```c
int hex_mocap_articulation_config_init(HexMocapArticulationConfig* config);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `config` | `HexMocapArticulationConfig*` | 输出 | 关节联动配置。调用前为带 struct_size 的结构填写 sizeof(*config)；成功后读取。 |

**返回值**　1 表示操作成功，0 表示操作失败。

**状态判读**　本次调用的结果由上列返回值表示。

<a id="hex_mocap_get_articulation_config"></a>
### `hex_mocap_get_articulation_config`

读取解剖关节策略。

```c
int hex_mocap_get_articulation_config(HexMocapHandle handle,int hand,HexMocapArticulationConfig* config);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `handle` | `HexMocapHandle` | 输入 | 动捕句柄，由调用者持有。 |
| `hand` | `int` | 输入 | 手侧，0 左手、1 右手。 |
| `config` | `HexMocapArticulationConfig*` | 输出 | 关节联动配置。调用前为带 struct_size 的结构填写 sizeof(*config)；成功后读取。 |

**返回值**　1 表示操作成功，0 表示操作失败。调用失败时不要使用本次输出。

**状态判读**　本次调用的结果由上列返回值表示。

<a id="hex_mocap_set_articulation_config"></a>
### `hex_mocap_set_articulation_config`

设置解剖关节策略。

```c
int hex_mocap_set_articulation_config(HexMocapHandle handle,int hand,const HexMocapArticulationConfig* config);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `handle` | `HexMocapHandle` | 输入 | 动捕句柄，由调用者持有。 |
| `hand` | `int` | 输入 | 手侧，0 左手、1 右手。 |
| `config` | `const HexMocapArticulationConfig*` | 输入 | 关节联动配置。传入已初始化、与本版布局一致的数据。 |

**返回值**　1 表示操作成功，0 表示操作失败。

**状态判读**　设置结果由本次返回值表示，可调用 `hex_mocap_get_articulation_config` 读回生效配置。

<a id="m-hex_calibration_policy_api"></a>
## 校准策略

[声明头文件](library/include/hex_glove/hex_calibration_policy_api.h)

[hex_mocap_get_calibration_policy](#hex_mocap_get_calibration_policy) · [hex_mocap_set_calibration_policy](#hex_mocap_set_calibration_policy)

<a id="hex_mocap_get_calibration_policy"></a>
### `hex_mocap_get_calibration_policy`

读取会话校准策略。

```c
int hex_mocap_get_calibration_policy(HexMocapHandle handle,int hand,HexMocapCalibrationPolicy* policy);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `handle` | `HexMocapHandle` | 输入 | 动捕句柄，由调用者持有。 |
| `hand` | `int` | 输入 | 手侧，0 左手、1 右手。 |
| `policy` | `HexMocapCalibrationPolicy*` | 输出 | 校准参考和策略。调用前为带 struct_size 的结构填写 sizeof(*policy)；成功后读取。 |

**返回值**　1 表示操作成功，0 表示操作失败。调用失败时不要使用本次输出。

**状态判读**　本次调用的结果由上列返回值表示。

<a id="hex_mocap_set_calibration_policy"></a>
### `hex_mocap_set_calibration_policy`

设置会话校准策略。

```c
int hex_mocap_set_calibration_policy(HexMocapHandle handle,int hand,const HexMocapCalibrationPolicy* policy);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `handle` | `HexMocapHandle` | 输入 | 动捕句柄，由调用者持有。 |
| `hand` | `int` | 输入 | 手侧，0 左手、1 右手。 |
| `policy` | `const HexMocapCalibrationPolicy*` | 输入 | 校准参考和策略。传入已初始化、与本版布局一致的数据。 |

**返回值**　1 表示操作成功，0 表示操作失败。

**状态判读**　设置结果由本次返回值表示，可调用 `hex_mocap_get_calibration_policy` 读回生效配置。

<a id="m-hex_device_workflow_api"></a>
## 接收器与硬件校准

[声明头文件](library/include/hex_glove/hex_device_workflow_api.h)

[hex_glove_is_receiver_open](#hex_glove_is_receiver_open) · [hex_hardware_calibration_init](#hex_hardware_calibration_init) · [hex_hardware_calibration_update](#hex_hardware_calibration_update)

<a id="hex_glove_is_receiver_open"></a>
### `hex_glove_is_receiver_open`

判断接收器是否打开。

```c
int hex_glove_is_receiver_open(HexGloveHandle glove);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `glove` | `HexGloveHandle` | 输入 | 手套句柄，由调用者持有。 |

**返回值**　1 为真，0 为假。无效句柄也可能返回 0。

**状态判读**　本次调用的结果由上列返回值表示。

<a id="hex_hardware_calibration_init"></a>
### `hex_hardware_calibration_init`

初始化硬件校准跟踪。

```c
int hex_hardware_calibration_init(HexHardwareCalibrationState* state,uint32_t required_readings);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `state` | `HexHardwareCalibrationState*` | 输出 | 需要的连续读数、已连续读数和 completed 完成标志。调用前为带 struct_size 的结构填写 sizeof(*state)；成功后读取。 |
| `required_readings` | `uint32_t` | 输入 | 达到完成条件所需连续一致读数，1–10000。 |

**返回值**　1 表示操作成功，0 表示操作失败。

**状态判读**　state.completed 为 1 表示完成。比较 consecutive_readings 与 required_readings 跟踪进度。[完成标志](SDK_STATUS.zh-CN.md#booleans)。

<a id="hex_hardware_calibration_update"></a>
### `hex_hardware_calibration_update`

按连接掩码更新连续读数并检查 completed。

```c
int hex_hardware_calibration_update(HexHardwareCalibrationState* state,const HexGloveHardwareInfo* infos2,uint32_t connected_mask);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `state` | `HexHardwareCalibrationState*` | 输入/输出 | 需要的连续读数、已连续读数和 completed 完成标志。沿用已初始化的状态实例，更新后读取并留给下一次调用。 |
| `infos2` | `const HexGloveHardwareInfo*` | 输入 | 恰好两个已初始化的硬件快照，元素 0 左手、1 右手，两项都填写 struct_size。 |
| `connected_mask` | `uint32_t` | 输入 | 当前在线手，0 无、1 左、2 右、3 双手。 |

**返回值**　1 已成功更新状态（含仍在等待）；0 状态版本、手掩码、传感器数或传入读数无效。完成条件看 completed。

**状态判读**　state.completed 为 1 表示完成。比较 consecutive_readings 与 required_readings 跟踪进度。[完成标志](SDK_STATUS.zh-CN.md#booleans)。

<a id="m-hex_display_filter_api"></a>
## 显示滤波

[声明头文件](library/include/hex_glove/hex_display_filter_api.h)

[hex_mocap_get_display_filter_config](#hex_mocap_get_display_filter_config) · [hex_mocap_set_display_filter_config](#hex_mocap_set_display_filter_config)

<a id="hex_mocap_get_display_filter_config"></a>
### `hex_mocap_get_display_filter_config`

读取显示滤波。

```c
int hex_mocap_get_display_filter_config(HexMocapHandle handle,HexMocapDisplayFilterConfig* config);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `handle` | `HexMocapHandle` | 输入 | 动捕句柄，由调用者持有。 |
| `config` | `HexMocapDisplayFilterConfig*` | 输出 | 最终显示姿态的滤波参数。调用前为带 struct_size 的结构填写 sizeof(*config)；成功后读取。 |

**返回值**　1 表示操作成功，0 表示操作失败。调用失败时不要使用本次输出。

**状态判读**　本次调用的结果由上列返回值表示。

<a id="hex_mocap_set_display_filter_config"></a>
### `hex_mocap_set_display_filter_config`

设置显示滤波。

```c
int hex_mocap_set_display_filter_config(HexMocapHandle handle,const HexMocapDisplayFilterConfig* config);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `handle` | `HexMocapHandle` | 输入 | 动捕句柄，由调用者持有。 |
| `config` | `const HexMocapDisplayFilterConfig*` | 输入 | 最终显示姿态的滤波参数。传入已初始化、与本版布局一致的数据。 |

**返回值**　1 表示操作成功，0 表示操作失败。

**状态判读**　设置结果由本次返回值表示，可调用 `hex_mocap_get_display_filter_config` 读回生效配置。

<a id="m-hex_glove_api"></a>
## 原始手套与设备

[声明头文件](library/include/hex_glove/hex_glove_api.h)

[hex_glove_create](#hex_glove_create) · [hex_glove_destroy](#hex_glove_destroy) · [hex_glove_get_device_snapshot](#hex_glove_get_device_snapshot) · [hex_glove_get_raw_hand_frame](#hex_glove_get_raw_hand_frame) · [hex_glove_get_receive_diagnostics](#hex_glove_get_receive_diagnostics) · [hex_glove_get_wired_open_mask](#hex_glove_get_wired_open_mask) · [hex_glove_send_get_route](#hex_glove_send_get_route)

<a id="hex_glove_create"></a>
### `hex_glove_create`

创建手套会话。

```c
HexGloveHandle hex_glove_create(void);
```

无参数。

**返回值**　非空为新句柄。NULL 表示未创建，检查传入配置、资源或文件。成功后须释放句柄。

**状态判读**　本次调用的结果由上列返回值表示。

<a id="hex_glove_destroy"></a>
### `hex_glove_destroy`

释放手套会话。

```c
void hex_glove_destroy(HexGloveHandle handle);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `handle` | `HexGloveHandle` | 输入 | 手套句柄，由调用者持有。调用后该句柄失效。 |

**返回值**　void，无返回值。

**状态判读**　释放完成后停用该句柄；该函数没有后续可查询的句柄状态。

<a id="hex_glove_get_device_snapshot"></a>
### `hex_glove_get_device_snapshot`

读取设备元信息快照。

```c
int hex_glove_get_device_snapshot(HexGloveHandle handle, HexGloveDeviceSnapshot* out);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `handle` | `HexGloveHandle` | 输入 | 手套句柄，由调用者持有。 |
| `out` | `HexGloveDeviceSnapshot*` | 输出 | 手套设备状态快照。调用前为带 struct_size 的结构填写 sizeof(*out)；成功后读取。 |

**返回值**　1 已复制设备快照；0 句柄或输出指针无效。

**状态判读**　本次调用的结果由上列返回值表示。

<a id="hex_glove_get_raw_hand_frame"></a>
### `hex_glove_get_raw_hand_frame`

读取单手原始帧并检查 root_live 和 tip_live。

```c
int hex_glove_get_raw_hand_frame(HexGloveHandle handle, int hand, HexGloveRawHandFrame* out_frame);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `handle` | `HexGloveHandle` | 输入 | 手套句柄，由调用者持有。 |
| `hand` | `int` | 输入 | 手侧，0 左手、1 右手。 |
| `out_frame` | `HexGloveRawHandFrame*` | 输出 | 指定手原始传感器帧。调用前为带 struct_size 的结构填写 sizeof(*out_frame)；成功后读取。 |

**返回值**　1 表示操作成功，0 表示操作失败。调用失败时不要使用本次输出。

**状态判读**　本次调用的结果由上列返回值表示。

<a id="hex_glove_get_receive_diagnostics"></a>
### `hex_glove_get_receive_diagnostics`

读取接收统计。

```c
int hex_glove_get_receive_diagnostics(HexGloveHandle handle, HexGloveReceiveDiagnostics* out);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `handle` | `HexGloveHandle` | 输入 | 手套句柄，由调用者持有。 |
| `out` | `HexGloveReceiveDiagnostics*` | 输出 | 接收统计和时间诊断快照。调用前为带 struct_size 的结构填写 sizeof(*out)；成功后读取。 |

**返回值**　1 表示操作成功，0 表示操作失败。调用失败时不要使用本次输出。

**状态判读**　本次调用的结果由上列返回值表示。

<a id="hex_glove_get_wired_open_mask"></a>
### `hex_glove_get_wired_open_mask`

读取打开的有线端口掩码。

```c
uint32_t hex_glove_get_wired_open_mask(HexGloveHandle handle);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `handle` | `HexGloveHandle` | 输入 | 手套句柄，由调用者持有。 |

**返回值**　位掩码。1 左手，2 右手，3 双手，0 表示空集合。

**状态判读**　返回值本身是手掩码。[手掩码](SDK_STATUS.zh-CN.md#HexMocapHandMask)。

<a id="hex_glove_send_get_route"></a>
### `hex_glove_send_get_route`

请求路由信息。

```c
void hex_glove_send_get_route(HexGloveHandle handle);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `handle` | `HexGloveHandle` | 输入 | 手套句柄，由调用者持有。 |

**返回值**　void，无返回值。

**状态判读**　命令写入和设备回报是两个步骤；读配置、ID 或硬件信息时继续检查对应缓存的有效性。

<a id="m-hex_mocap_api"></a>
## 动捕、模型与校准

[声明头文件](library/include/hex_glove/hex_mocap_api.h)

[hex_mocap_auto_geometry_skip](#hex_mocap_auto_geometry_skip) · [hex_mocap_cancel_r](#hex_mocap_cancel_r) · [hex_mocap_contact_recapture](#hex_mocap_contact_recapture) · [hex_mocap_create](#hex_mocap_create) · [hex_mocap_destroy](#hex_mocap_destroy) · [hex_mocap_driver_config_init](#hex_mocap_driver_config_init) · [hex_mocap_get_auto_geometry_state](#hex_mocap_get_auto_geometry_state) · [hex_mocap_get_contact_endpoint_status](#hex_mocap_get_contact_endpoint_status) · [hex_mocap_get_contact_quality](#hex_mocap_get_contact_quality) · [hex_mocap_get_contact_trajectory](#hex_mocap_get_contact_trajectory) · [hex_mocap_get_display_pose](#hex_mocap_get_display_pose) · [hex_mocap_get_driver_config](#hex_mocap_get_driver_config) · [hex_mocap_get_hand_calib_results](#hex_mocap_get_hand_calib_results) · [hex_mocap_get_hand_driver_state](#hex_mocap_get_hand_driver_state) · [hex_mocap_get_hand_shape](#hex_mocap_get_hand_shape) · [hex_mocap_get_live_render_pose](#hex_mocap_get_live_render_pose) · [hex_mocap_get_personal_geometry](#hex_mocap_get_personal_geometry) · [hex_mocap_get_personal_geometry_status](#hex_mocap_get_personal_geometry_status) · [hex_mocap_get_pip_priority_config](#hex_mocap_get_pip_priority_config) · [hex_mocap_get_profile_r_changed_mask](#hex_mocap_get_profile_r_changed_mask) · [hex_mocap_get_profile_zero_mask](#hex_mocap_get_profile_zero_mask) · [hex_mocap_get_r_capture_diagnostic](#hex_mocap_get_r_capture_diagnostic) · [hex_mocap_get_r_capture_info](#hex_mocap_get_r_capture_info) · [hex_mocap_get_skeleton_definition](#hex_mocap_get_skeleton_definition) · [hex_mocap_profile_import](#hex_mocap_profile_import) · [hex_mocap_profile_points_json](#hex_mocap_profile_points_json) · [hex_mocap_profile_save](#hex_mocap_profile_save) · [hex_mocap_set_driver_config](#hex_mocap_set_driver_config) · [hex_mocap_set_hand_shape](#hex_mocap_set_hand_shape) · [hex_mocap_set_legacy_live_recovery](#hex_mocap_set_legacy_live_recovery) · [hex_mocap_set_opposition_assist_enabled](#hex_mocap_set_opposition_assist_enabled) · [hex_mocap_set_original_contact_assist](#hex_mocap_set_original_contact_assist) · [hex_mocap_set_palm_process_enable](#hex_mocap_set_palm_process_enable) · [hex_mocap_set_pip_priority_config](#hex_mocap_set_pip_priority_config) · [hex_mocap_set_preserve_r_on_input_loss](#hex_mocap_set_preserve_r_on_input_loss) · [hex_mocap_set_skeleton_definition](#hex_mocap_set_skeleton_definition) · [hex_mocap_set_thumb_g_standard](#hex_mocap_set_thumb_g_standard) · [hex_mocap_seven_step_begin_endpoints](#hex_mocap_seven_step_begin_endpoints) · [hex_mocap_seven_step_cancel](#hex_mocap_seven_step_cancel) · [hex_mocap_seven_step_get_state](#hex_mocap_seven_step_get_state) · [hex_mocap_start_guarded_profile_r](#hex_mocap_start_guarded_profile_r) · [hex_mocap_start_r_capture_remount](#hex_mocap_start_r_capture_remount)

<a id="hex_mocap_auto_geometry_skip"></a>
### `hex_mocap_auto_geometry_skip`

跳过自动手型步骤。

```c
int hex_mocap_auto_geometry_skip(HexMocapHandle handle);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `handle` | `HexMocapHandle` | 输入 | 动捕句柄，由调用者持有。 |

**返回值**　1 表示操作成功，0 表示操作失败。

**状态判读**　轮询 hex_mocap_get_auto_geometry_state，分别检查 state、accepted_mask 与 reason[hand]。[几何阶段与原因](SDK_STATUS.zh-CN.md#geometry)。

<a id="hex_mocap_cancel_r"></a>
### `hex_mocap_cancel_r`

取消 R 采样。

```c
int hex_mocap_cancel_r(HexMocapHandle handle);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `handle` | `HexMocapHandle` | 输入 | 动捕句柄，由调用者持有。 |

**返回值**　1 表示操作成功，0 表示操作失败。

**状态判读**　轮询 hex_mocap_get_r_capture_info；失败时以 hex_mocap_get_r_capture_diagnostic 的 stage 和 reason 定位。[R 状态](SDK_STATUS.zh-CN.md#HexMocapRCaptureState)、[R 诊断原因](SDK_STATUS.zh-CN.md#HexMocapRDiagnosticReason)。

<a id="hex_mocap_contact_recapture"></a>
### `hex_mocap_contact_recapture`

重新采集指定接触点。

```c
int hex_mocap_contact_recapture(HexMocapHandle handle, int hand_mask);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `handle` | `HexMocapHandle` | 输入 | 动捕句柄，由调用者持有。 |
| `hand_mask` | `int` | 输入 | 参与操作的手，1 左、2 右、3 双手。 |

**返回值**　1 表示操作成功，0 表示操作失败。

**状态判读**　当前所选手的端点进度见 hex_mocap_get_contact_endpoint_status；阶段和未满足条件分别解读。[端点阶段](SDK_STATUS.zh-CN.md#HexMocapContactEndpointPhase)、[采集等待位](SDK_STATUS.zh-CN.md#HexMocapContactCapturePending)。

<a id="hex_mocap_create"></a>
### `hex_mocap_create`

创建动捕会话，可传空手套句柄进行离线解算。

```c
HexMocapHandle hex_mocap_create(HexGloveHandle glove);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `glove` | `HexGloveHandle` | 输入 | 借用活跃手套句柄；传 NULL 可创建离线动捕会话。 |

**返回值**　非空为新句柄。NULL 表示未创建，检查传入配置、资源或文件。成功后须释放句柄。

**状态判读**　本次调用的结果由上列返回值表示。

<a id="hex_mocap_destroy"></a>
### `hex_mocap_destroy`

释放动捕会话。

```c
void hex_mocap_destroy(HexMocapHandle handle);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `handle` | `HexMocapHandle` | 输入 | 动捕句柄，由调用者持有。调用后该句柄失效。 |

**返回值**　void，无返回值。

**状态判读**　释放完成后停用该句柄；该函数没有后续可查询的句柄状态。

<a id="hex_mocap_driver_config_init"></a>
### `hex_mocap_driver_config_init`

初始化驱动参数。

```c
int hex_mocap_driver_config_init(HexMocapDriverConfig* config, int preset);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `config` | `HexMocapDriverConfig*` | 输出 | 骨架驱动和传感器配置。调用前为带 struct_size 的结构填写 sizeof(*config)；成功后读取。 |
| `preset` | `int` | 输入 | 0 旧驱动预设、1 当前 Unity 驱动预设。 |

**返回值**　1 表示操作成功，0 表示操作失败。

**状态判读**　本次调用的结果由上列返回值表示。

<a id="hex_mocap_get_auto_geometry_state"></a>
### `hex_mocap_get_auto_geometry_state`

读取自动手型采集阶段。

```c
int hex_mocap_get_auto_geometry_state(HexMocapHandle handle, HexMocapAutoGeometryState* state);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `handle` | `HexMocapHandle` | 输入 | 动捕句柄，由调用者持有。 |
| `state` | `HexMocapAutoGeometryState*` | 输出 | 几何采集阶段、样本数、手掩码和拟合原因。调用前为带 struct_size 的结构填写 sizeof(*state)；成功后读取。 |

**返回值**　1 表示操作成功，0 表示操作失败。调用失败时不要使用本次输出。

**状态判读**　轮询 hex_mocap_get_auto_geometry_state，分别检查 state、accepted_mask 与 reason[hand]。[几何阶段与原因](SDK_STATUS.zh-CN.md#geometry)。

<a id="hex_mocap_get_contact_endpoint_status"></a>
### `hex_mocap_get_contact_endpoint_status`

查询当前接触端点阶段。

```c
int hex_mocap_get_contact_endpoint_status(HexMocapHandle handle, int hand, HexMocapContactEndpointStatus* status);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `handle` | `HexMocapHandle` | 输入 | 动捕句柄，由调用者持有。 |
| `hand` | `int` | 输入 | 手侧，0 左手、1 右手。 |
| `status` | `HexMocapContactEndpointStatus*` | 输出 | 端点采集阶段、已完成端点和待满足条件。调用前为带 struct_size 的结构填写 sizeof(*status)；成功后读取。 |

**返回值**　1 取得结果。0 表示未取得结果，可能是缺少有效数据、条件尚未满足或参数被拒绝。先核对输入，再读取相应状态。

**状态判读**　当前所选手的端点进度见 hex_mocap_get_contact_endpoint_status；阶段和未满足条件分别解读。[端点阶段](SDK_STATUS.zh-CN.md#HexMocapContactEndpointPhase)、[采集等待位](SDK_STATUS.zh-CN.md#HexMocapContactCapturePending)。

<a id="hex_mocap_get_contact_quality"></a>
### `hex_mocap_get_contact_quality`

读取接触质量。

```c
int hex_mocap_get_contact_quality(HexMocapHandle handle, int hand, HexMocapContactQuality* quality);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `handle` | `HexMocapHandle` | 输入 | 动捕句柄，由调用者持有。 |
| `hand` | `int` | 输入 | 手侧，0 左手、1 右手。 |
| `quality` | `HexMocapContactQuality*` | 输出 | 接触验证掩码、运动跨度和端点误差。调用前为带 struct_size 的结构填写 sizeof(*quality)；成功后读取。 |

**返回值**　1 表示操作成功，0 表示操作失败。调用失败时不要使用本次输出。

**状态判读**　当前所选手的端点进度见 hex_mocap_get_contact_endpoint_status；阶段和未满足条件分别解读。[端点阶段](SDK_STATUS.zh-CN.md#HexMocapContactEndpointPhase)、[采集等待位](SDK_STATUS.zh-CN.md#HexMocapContactCapturePending)。

<a id="hex_mocap_get_contact_trajectory"></a>
### `hex_mocap_get_contact_trajectory`

读取接触轨迹样本。

```c
int hex_mocap_get_contact_trajectory(HexMocapHandle handle,int hand,int finger,HexMocapContactSample* samples,uint32_t capacity,uint32_t* count);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `handle` | `HexMocapHandle` | 输入 | 动捕句柄，由调用者持有。 |
| `hand` | `int` | 输入 | 手侧，0 左手、1 右手。 |
| `finger` | `int` | 输入 | 索引 0 食指、1 中指、2 无名指、3 小指。 |
| `samples` | `HexMocapContactSample*` | 输出 | 接收 HexMocapContactSample 数组；传 NULL 且 capacity=0 可先查询样本总数。 |
| `capacity` | `uint32_t` | 输入 | 可容纳的样本元素数。 |
| `count` | `uint32_t*` | 输出 | 必须提供，接收可用轨迹样本总数，单位为元素。 |

**返回值**　1 长度查询或复制成功；0 参数错误或数组不足。若仅容量不足，count 已写入所需样本数。

**状态判读**　当前所选手的端点进度见 hex_mocap_get_contact_endpoint_status；阶段和未满足条件分别解读。[端点阶段](SDK_STATUS.zh-CN.md#HexMocapContactEndpointPhase)、[采集等待位](SDK_STATUS.zh-CN.md#HexMocapContactCapturePending)。

<a id="hex_mocap_get_display_pose"></a>
### `hex_mocap_get_display_pose`

读取显示姿态并检查 valid_mask 和 tracked_mask。

```c
int hex_mocap_get_display_pose(HexMocapHandle handle, int hand, HexMocapDisplayPose* pose);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `handle` | `HexMocapHandle` | 输入 | 动捕句柄，由调用者持有。 |
| `hand` | `int` | 输入 | 手侧，0 左手、1 右手。 |
| `pose` | `HexMocapDisplayPose*` | 输出 | 21 节点局部与世界姿态，读取前检查 valid_mask / tracked_mask。调用前为带 struct_size 的结构填写 sizeof(*pose)；成功后读取。 |

**返回值**　1 取得结果。0 表示未取得结果，可能是缺少有效数据、条件尚未满足或参数被拒绝。先核对输入，再读取相应状态。

**状态判读**　valid_mask 按 21 个显示节点置位。实时数据用 tracked_mask 判断跟踪，缓存读取成功也要核对时间戳。

<a id="hex_mocap_get_driver_config"></a>
### `hex_mocap_get_driver_config`

读取驱动参数。

```c
int hex_mocap_get_driver_config(HexMocapHandle handle, HexMocapDriverConfig* config);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `handle` | `HexMocapHandle` | 输入 | 动捕句柄，由调用者持有。 |
| `config` | `HexMocapDriverConfig*` | 输出 | 骨架驱动和传感器配置。调用前为带 struct_size 的结构填写 sizeof(*config)；成功后读取。 |

**返回值**　1 表示操作成功，0 表示操作失败。调用失败时不要使用本次输出。

**状态判读**　本次调用的结果由上列返回值表示。

<a id="hex_mocap_get_hand_calib_results"></a>
### `hex_mocap_get_hand_calib_results`

读取单手校准结果。

```c
int hex_mocap_get_hand_calib_results( HexMocapHandle handle, int hand, HexMocapHandCalibResults* out);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `handle` | `HexMocapHandle` | 输入 | 动捕句柄，由调用者持有。 |
| `hand` | `int` | 输入 | 手侧，0 左手、1 右手。 |
| `out` | `HexMocapHandCalibResults*` | 输出 | 单手各项标定结果和可用标志。调用前为带 struct_size 的结构填写 sizeof(*out)；成功后读取。 |

**返回值**　1 表示操作成功，0 表示操作失败。调用失败时不要使用本次输出。

**状态判读**　逐位检查各标定分项。[标定结果位](SDK_STATUS.zh-CN.md#HexMocapCalibFlags)。

<a id="hex_mocap_get_hand_driver_state"></a>
### `hex_mocap_get_hand_driver_state`

读取单手驱动有效性与代次。

```c
int hex_mocap_get_hand_driver_state(HexMocapHandle handle, int hand, HexMocapHandDriverState* state);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `handle` | `HexMocapHandle` | 输入 | 动捕句柄，由调用者持有。 |
| `hand` | `int` | 输入 | 手侧，0 左手、1 右手。 |
| `state` | `HexMocapHandDriverState*` | 输出 | 该手输入、布局和 R 参考状态标志。调用前为带 struct_size 的结构填写 sizeof(*state)；成功后读取。 |

**返回值**　1 表示操作成功，0 表示操作失败。调用失败时不要使用本次输出。

**状态判读**　按位判断手是否在线、输入是否有效、是否具有 R 参考。[手驱动标志](SDK_STATUS.zh-CN.md#HexMocapHandDriverFlags)。

<a id="hex_mocap_get_hand_shape"></a>
### `hex_mocap_get_hand_shape`

读取手型。

```c
int hex_mocap_get_hand_shape(HexMocapHandle handle, int hand, HexMocapHandShape* shape);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `handle` | `HexMocapHandle` | 输入 | 动捕句柄，由调用者持有。 |
| `hand` | `int` | 输入 | 手侧，0 左手、1 右手。 |
| `shape` | `HexMocapHandShape*` | 输出 | 手型与骨骼比例。调用前为带 struct_size 的结构填写 sizeof(*shape)；成功后读取。 |

**返回值**　1 表示操作成功，0 表示操作失败。调用失败时不要使用本次输出。

**状态判读**　本次调用的结果由上列返回值表示。

<a id="hex_mocap_get_live_render_pose"></a>
### `hex_mocap_get_live_render_pose`

读取实时渲染姿态。

```c
int hex_mocap_get_live_render_pose(HexMocapHandle handle, int hand, HexMocapDisplayPose* pose);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `handle` | `HexMocapHandle` | 输入 | 动捕句柄，由调用者持有。 |
| `hand` | `int` | 输入 | 手侧，0 左手、1 右手。 |
| `pose` | `HexMocapDisplayPose*` | 输出 | 21 节点局部与世界姿态，读取前检查 valid_mask / tracked_mask。调用前为带 struct_size 的结构填写 sizeof(*pose)；成功后读取。 |

**返回值**　1 取得结果。0 表示未取得结果，可能是缺少有效数据、条件尚未满足或参数被拒绝。先核对输入，再读取相应状态。

**状态判读**　valid_mask 按 21 个显示节点置位。实时数据用 tracked_mask 判断跟踪，缓存读取成功也要核对时间戳。

<a id="hex_mocap_get_personal_geometry"></a>
### `hex_mocap_get_personal_geometry`

读取个人骨骼几何。

```c
int hex_mocap_get_personal_geometry(HexMocapHandle handle, int hand, HexMocapPersonalGeometry* geometry);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `handle` | `HexMocapHandle` | 输入 | 动捕句柄，由调用者持有。 |
| `hand` | `int` | 输入 | 手侧，0 左手、1 右手。 |
| `geometry` | `HexMocapPersonalGeometry*` | 输出 | 当前手个人几何参数。调用前为带 struct_size 的结构填写 sizeof(*geometry)；成功后读取。 |

**返回值**　1 表示操作成功，0 表示操作失败。调用失败时不要使用本次输出。

**状态判读**　本次调用的结果由上列返回值表示。

<a id="hex_mocap_get_personal_geometry_status"></a>
### `hex_mocap_get_personal_geometry_status`

查询个人手型校准证据与验证误差。

```c
int hex_mocap_get_personal_geometry_status(HexMocapHandle handle, int hand, HexMocapPersonalGeometryStatus* status);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `handle` | `HexMocapHandle` | 输入 | 动捕句柄，由调用者持有。 |
| `hand` | `int` | 输入 | 手侧，0 左手、1 右手。 |
| `status` | `HexMocapPersonalGeometryStatus*` | 输出 | 逐指观测和验证掩码、样本数、以米为单位的模型误差。调用前为带 struct_size 的结构填写 sizeof(*status)；成功后读取。 |

**返回值**　1 表示操作成功，0 表示操作失败。调用失败时不要使用本次输出。

**状态判读**　查看 calibration_complete、observed_finger_mask 和 verified_finger_mask；model_contact_worst_m 为 −1 表示没有回放验证结果。

<a id="hex_mocap_get_pip_priority_config"></a>
### `hex_mocap_get_pip_priority_config`

读取 PIP 优先级。

```c
int hex_mocap_get_pip_priority_config(HexMocapHandle handle,int finger,float* out_start,float* out_width);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `handle` | `HexMocapHandle` | 输入 | 动捕句柄，由调用者持有。 |
| `finger` | `int` | 输入 | 索引 0 食指、1 中指、2 无名指，参数由双手共用。 |
| `out_start` | `float*` | 输出 | 接收 PIP 优先过渡起点，单位度。 |
| `out_width` | `float*` | 输出 | 接收 PIP 优先过渡宽度，单位度。 |

**返回值**　1 表示操作成功，0 表示操作失败。调用失败时不要使用本次输出。

**状态判读**　本次调用的结果由上列返回值表示。

<a id="hex_mocap_get_profile_r_changed_mask"></a>
### `hex_mocap_get_profile_r_changed_mask`

读取此次档案 R 变化的手。

```c
int hex_mocap_get_profile_r_changed_mask(HexMocapHandle handle);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `handle` | `HexMocapHandle` | 输入 | 动捕句柄，由调用者持有。 |

**返回值**　位掩码。1 左手，2 右手，3 双手，0 表示空集合。

**状态判读**　返回值本身是手掩码。[手掩码](SDK_STATUS.zh-CN.md#HexMocapHandMask)。

<a id="hex_mocap_get_profile_zero_mask"></a>
### `hex_mocap_get_profile_zero_mask`

读取已有档案零位的手。

```c
int hex_mocap_get_profile_zero_mask(HexMocapHandle handle);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `handle` | `HexMocapHandle` | 输入 | 动捕句柄，由调用者持有。 |

**返回值**　位掩码。1 左手，2 右手，3 双手，0 表示空集合。

**状态判读**　返回值本身是手掩码。[手掩码](SDK_STATUS.zh-CN.md#HexMocapHandMask)。

<a id="hex_mocap_get_r_capture_diagnostic"></a>
### `hex_mocap_get_r_capture_diagnostic`

读取 R 采样阶段及失败原因。

```c
int hex_mocap_get_r_capture_diagnostic(HexMocapHandle handle, HexMocapRCaptureDiagnostic* diagnostic);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `handle` | `HexMocapHandle` | 输入 | 动捕句柄，由调用者持有。 |
| `diagnostic` | `HexMocapRCaptureDiagnostic*` | 输出 | R 校准的 stage、reason、失败手和样本证据。调用前为带 struct_size 的结构填写 sizeof(*diagnostic)；成功后读取。调用前另设 version=1。 |

**返回值**　1 表示操作成功，0 表示操作失败。调用失败时不要使用本次输出。

**状态判读**　轮询 hex_mocap_get_r_capture_info；失败时以 hex_mocap_get_r_capture_diagnostic 的 stage 和 reason 定位。[R 状态](SDK_STATUS.zh-CN.md#HexMocapRCaptureState)、[R 诊断原因](SDK_STATUS.zh-CN.md#HexMocapRDiagnosticReason)。

<a id="hex_mocap_get_r_capture_info"></a>
### `hex_mocap_get_r_capture_info`

读取 R 采样进度和状态。

```c
int hex_mocap_get_r_capture_info(HexMocapHandle handle, HexMocapRCaptureInfo* info);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `handle` | `HexMocapHandle` | 输入 | 动捕句柄，由调用者持有。 |
| `info` | `HexMocapRCaptureInfo*` | 输出 | R 采集的状态、手掩码和 0–1 进度。调用前为带 struct_size 的结构填写 sizeof(*info)；成功后读取。 |

**返回值**　1 表示操作成功，0 表示操作失败。调用失败时不要使用本次输出。

**状态判读**　轮询 hex_mocap_get_r_capture_info；失败时以 hex_mocap_get_r_capture_diagnostic 的 stage 和 reason 定位。[R 状态](SDK_STATUS.zh-CN.md#HexMocapRCaptureState)、[R 诊断原因](SDK_STATUS.zh-CN.md#HexMocapRDiagnosticReason)。

<a id="hex_mocap_get_skeleton_definition"></a>
### `hex_mocap_get_skeleton_definition`

读取显示骨架。

```c
int hex_mocap_get_skeleton_definition(HexMocapHandle handle, int hand, HexMocapSkeletonDefinition* definition);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `handle` | `HexMocapHandle` | 输入 | 动捕句柄，由调用者持有。 |
| `hand` | `int` | 输入 | 手侧，0 左手、1 右手。 |
| `definition` | `HexMocapSkeletonDefinition*` | 输出 | 21 节点的父子关系和静止局部变换，位置为米、旋转为四元数。调用前为带 struct_size 的结构填写 sizeof(*definition)；成功后读取。 |

**返回值**　1 表示操作成功，0 表示操作失败。调用失败时不要使用本次输出。

**状态判读**　本次调用的结果由上列返回值表示。

<a id="hex_mocap_profile_import"></a>
### `hex_mocap_profile_import`

导入二进制校准档案。

```c
int hex_mocap_profile_import(HexMocapHandle handle, const void* buffer, uint32_t size);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `handle` | `HexMocapHandle` | 输入 | 动捕句柄，由调用者持有。 |
| `buffer` | `const void*` | 输入 | 含完整档案的只读二进制缓冲区，长度由 size 指定。 |
| `size` | `uint32_t` | 输入 | 档案缓冲区实际字节数。 |

**返回值**　1 表示操作成功，0 表示操作失败。

**状态判读**　本次调用的结果由上列返回值表示。

<a id="hex_mocap_profile_points_json"></a>
### `hex_mocap_profile_points_json`

导出校准点 JSON。

```c
int hex_mocap_profile_points_json(HexMocapHandle handle, char* output, uint32_t capacity, uint32_t* required_size);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `handle` | `HexMocapHandle` | 输入 | 动捕句柄，由调用者持有。 |
| `output` | `char*` | 输出 | 接收 UTF-8 文本，先查容量时传 NULL 并将 capacity 置 0。 |
| `capacity` | `uint32_t` | 输入 | 输出缓冲区可写字节数，包含末尾 NUL 的空间。先查长度时传 0。 |
| `required_size` | `uint32_t*` | 输出 | 必须提供，接收 JSON 所需字节数，含末尾 NUL。 |

**返回值**　1 长度查询或 JSON 写入成功；0 表示没有可导出的点表、参数无效、写入容量不足或生成失败。

**状态判读**　本次调用的结果由上列返回值表示。

<a id="hex_mocap_profile_save"></a>
### `hex_mocap_profile_save`

保存校准档案。

```c
int hex_mocap_profile_save(HexMocapHandle handle, const char* path_utf8);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `handle` | `HexMocapHandle` | 输入 | 动捕句柄，由调用者持有。 |
| `path_utf8` | `const char*` | 输入 | 目标文件路径，UTF-8 且以 NUL 结尾。 |

**返回值**　1 表示操作成功，0 表示操作失败。

**状态判读**　本次调用的结果由上列返回值表示。

<a id="hex_mocap_set_driver_config"></a>
### `hex_mocap_set_driver_config`

设置驱动参数。

```c
int hex_mocap_set_driver_config(HexMocapHandle handle, const HexMocapDriverConfig* config);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `handle` | `HexMocapHandle` | 输入 | 动捕句柄，由调用者持有。 |
| `config` | `const HexMocapDriverConfig*` | 输入 | 骨架驱动和传感器配置。传入已初始化、与本版布局一致的数据。 |

**返回值**　1 表示操作成功，0 表示操作失败。

**状态判读**　设置结果由本次返回值表示，可调用 `hex_mocap_get_driver_config` 读回生效配置。

<a id="hex_mocap_set_hand_shape"></a>
### `hex_mocap_set_hand_shape`

设置手型。

```c
int hex_mocap_set_hand_shape(HexMocapHandle handle, int hand, const HexMocapHandShape* shape);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `handle` | `HexMocapHandle` | 输入 | 动捕句柄，由调用者持有。 |
| `hand` | `int` | 输入 | 手侧，0 左手、1 右手。 |
| `shape` | `const HexMocapHandShape*` | 输入 | 手型与骨骼比例。传入已初始化、与本版布局一致的数据。 |

**返回值**　1 表示操作成功，0 表示操作失败。

**状态判读**　设置结果由本次返回值表示，可调用 `hex_mocap_get_hand_shape` 读回生效配置。

<a id="hex_mocap_set_legacy_live_recovery"></a>
### `hex_mocap_set_legacy_live_recovery`

开关旧版实时恢复策略。

```c
int hex_mocap_set_legacy_live_recovery(HexMocapHandle handle, int enabled);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `handle` | `HexMocapHandle` | 输入 | 动捕句柄，由调用者持有。 |
| `enabled` | `int` | 输入 | 开关，0 关闭、1 开启。 |

**返回值**　1 表示操作成功，0 表示操作失败。

**状态判读**　本次调用的结果由上列返回值表示。

<a id="hex_mocap_set_opposition_assist_enabled"></a>
### `hex_mocap_set_opposition_assist_enabled`

开关拇指对掌辅助。

```c
int hex_mocap_set_opposition_assist_enabled(HexMocapHandle handle, int enabled);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `handle` | `HexMocapHandle` | 输入 | 动捕句柄，由调用者持有。 |
| `enabled` | `int` | 输入 | 开关，0 关闭、1 开启。 |

**返回值**　1 表示操作成功，0 表示操作失败。

**状态判读**　本次调用的结果由上列返回值表示。

<a id="hex_mocap_set_original_contact_assist"></a>
### `hex_mocap_set_original_contact_assist`

开关原始接触辅助。

```c
int hex_mocap_set_original_contact_assist(HexMocapHandle handle, int hand, float strength);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `handle` | `HexMocapHandle` | 输入 | 动捕句柄，由调用者持有。 |
| `hand` | `int` | 输入 | 手侧，0 左手、1 右手。 |
| `strength` | `float` | 输入 | 该手的原始接触辅助强度，有限值 0–1。 |

**返回值**　1 表示操作成功，0 表示操作失败。

**状态判读**　本次调用的结果由上列返回值表示。

<a id="hex_mocap_set_palm_process_enable"></a>
### `hex_mocap_set_palm_process_enable`

开关手掌处理。

```c
void hex_mocap_set_palm_process_enable( HexMocapHandle handle, int enable_skew, int enable_adaptive_symmetry, int enable_range_clamp, int enable_adaptive_thumb);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `handle` | `HexMocapHandle` | 输入 | 动捕句柄，由调用者持有。 |
| `enable_skew` | `int` | 输入 | 掌面倾斜处理开关，0 关、1 开。 |
| `enable_adaptive_symmetry` | `int` | 输入 | 自适应对称处理开关，0 关、1 开。 |
| `enable_range_clamp` | `int` | 输入 | 范围限幅开关，0 关、1 开。 |
| `enable_adaptive_thumb` | `int` | 输入 | 自适应拇指处理开关，0 关、1 开。 |

**返回值**　void，无返回值。

**状态判读**　直接设置四项开关，调用签名为 void，没有单独返回码。

<a id="hex_mocap_set_pip_priority_config"></a>
### `hex_mocap_set_pip_priority_config`

设置 PIP 优先级。

```c
int hex_mocap_set_pip_priority_config(HexMocapHandle handle,int finger,float start,float width);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `handle` | `HexMocapHandle` | 输入 | 动捕句柄，由调用者持有。 |
| `finger` | `int` | 输入 | 索引 0 食指、1 中指、2 无名指，参数由双手共用。 |
| `start` | `float` | 输入 | PIP 优先过渡起点，0–80 度；start+width≤180，90/(185−start−width/2)≤0.95。 |
| `width` | `float` | 输入 | PIP 优先过渡角宽度，1–60 度，受与 start 的联合约束。 |

**返回值**　1 表示操作成功，0 表示操作失败。

**状态判读**　设置结果由本次返回值表示，可调用 `hex_mocap_get_pip_priority_config` 读回生效配置。

<a id="hex_mocap_set_preserve_r_on_input_loss"></a>
### `hex_mocap_set_preserve_r_on_input_loss`

配置短暂丢帧时的 R 保留策略。

```c
int hex_mocap_set_preserve_r_on_input_loss(HexMocapHandle handle, int enabled);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `handle` | `HexMocapHandle` | 输入 | 动捕句柄，由调用者持有。 |
| `enabled` | `int` | 输入 | 开关，0 关闭、1 开启。 |

**返回值**　1 表示操作成功，0 表示操作失败。

**状态判读**　本次调用的结果由上列返回值表示。

<a id="hex_mocap_set_skeleton_definition"></a>
### `hex_mocap_set_skeleton_definition`

绑定显示骨架。

```c
int hex_mocap_set_skeleton_definition(HexMocapHandle handle, int hand, const HexMocapSkeletonDefinition* definition);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `handle` | `HexMocapHandle` | 输入 | 动捕句柄，由调用者持有。 |
| `hand` | `int` | 输入 | 手侧，0 左手、1 右手。 |
| `definition` | `const HexMocapSkeletonDefinition*` | 输入 | 21 节点的父子关系和静止局部变换，位置为米、旋转为四元数。传入已初始化、与本版布局一致的数据。 |

**返回值**　1 表示操作成功，0 表示操作失败。

**状态判读**　设置结果由本次返回值表示，可调用 `hex_mocap_get_skeleton_definition` 读回生效配置。

<a id="hex_mocap_set_thumb_g_standard"></a>
### `hex_mocap_set_thumb_g_standard`

设置拇指标准参考。

```c
int hex_mocap_set_thumb_g_standard( HexMocapHandle handle, int hand, const float* root_xyzw4, const float* tip_xyzw4);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `handle` | `HexMocapHandle` | 输入 | 动捕句柄，由调用者持有。 |
| `hand` | `int` | 输入 | 手侧，0 左手、1 右手。 |
| `root_xyzw4` | `const float*` | 输入 | 拇指根部参考四元数，4 个 float 按 x、y、z、w 排列。 |
| `tip_xyzw4` | `const float*` | 输入 | 拇指末端参考四元数，4 个 float 按 x、y、z、w 排列。 |

**返回值**　1 表示操作成功，0 表示操作失败。

**状态判读**　本次调用的结果由上列返回值表示。

<a id="hex_mocap_seven_step_begin_endpoints"></a>
### `hex_mocap_seven_step_begin_endpoints`

按实际手套布局启动端点校准。

```c
int hex_mocap_seven_step_begin_endpoints(HexMocapHandle handle, int hand_mask);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `handle` | `HexMocapHandle` | 输入 | 动捕句柄，由调用者持有。 |
| `hand_mask` | `int` | 输入 | 参与操作的手，1 左、2 右、3 双手。 |

**返回值**　1 请求已接受，0 拒绝。最终结果须再查询对应状态。

**状态判读**　轮询 hex_mocap_seven_step_get_state，读取 state、step 和 pending_mask。[七步流程](SDK_STATUS.zh-CN.md#seven)、[待满足条件位](SDK_STATUS.zh-CN.md#HexMocapContactCapturePending)。

<a id="hex_mocap_seven_step_cancel"></a>
### `hex_mocap_seven_step_cancel`

取消七步校准。

```c
int hex_mocap_seven_step_cancel(HexMocapHandle handle);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `handle` | `HexMocapHandle` | 输入 | 动捕句柄，由调用者持有。 |

**返回值**　1 表示操作成功，0 表示操作失败。

**状态判读**　轮询 hex_mocap_seven_step_get_state，读取 state、step 和 pending_mask。[七步流程](SDK_STATUS.zh-CN.md#seven)、[待满足条件位](SDK_STATUS.zh-CN.md#HexMocapContactCapturePending)。

<a id="hex_mocap_seven_step_get_state"></a>
### `hex_mocap_seven_step_get_state`

读取七步状态、进度和待处理标志。

```c
int hex_mocap_seven_step_get_state(HexMocapHandle handle, HexMocapSevenStepState* state);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `handle` | `HexMocapHandle` | 输入 | 动捕句柄，由调用者持有。 |
| `state` | `HexMocapSevenStepState*` | 输出 | 当前步骤、完成步骤及待满足条件。调用前为带 struct_size 的结构填写 sizeof(*state)；成功后读取。 |

**返回值**　1 表示操作成功，0 表示操作失败。调用失败时不要使用本次输出。

**状态判读**　轮询 hex_mocap_seven_step_get_state，读取 state、step 和 pending_mask。[七步流程](SDK_STATUS.zh-CN.md#seven)、[待满足条件位](SDK_STATUS.zh-CN.md#HexMocapContactCapturePending)。

<a id="hex_mocap_start_guarded_profile_r"></a>
### `hex_mocap_start_guarded_profile_r`

使用档案保护约束执行 R。

```c
int hex_mocap_start_guarded_profile_r(HexMocapHandle handle,int hand_mask,float seconds);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `handle` | `HexMocapHandle` | 输入 | 动捕句柄，由调用者持有。 |
| `hand_mask` | `int` | 输入 | 参与操作的手，1 左、2 右、3 双手。 |
| `seconds` | `float` | 输入 | R 参考采集时长，单位秒。允许 0.5–10 秒。 |

**返回值**　1 请求已接受，0 拒绝。最终结果须再查询对应状态。

**状态判读**　轮询 hex_mocap_get_r_capture_info；失败时以 hex_mocap_get_r_capture_diagnostic 的 stage 和 reason 定位。[R 状态](SDK_STATUS.zh-CN.md#HexMocapRCaptureState)、[R 诊断原因](SDK_STATUS.zh-CN.md#HexMocapRDiagnosticReason)。

<a id="hex_mocap_start_r_capture_remount"></a>
### `hex_mocap_start_r_capture_remount`

开始重新佩戴 R 采样。

```c
int hex_mocap_start_r_capture_remount(HexMocapHandle handle, int hand_mask, float seconds);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `handle` | `HexMocapHandle` | 输入 | 动捕句柄，由调用者持有。 |
| `hand_mask` | `int` | 输入 | 参与操作的手，1 左、2 右、3 双手。 |
| `seconds` | `float` | 输入 | R 参考采集时长，单位秒。允许 0.05–10 秒。 |

**返回值**　1 请求已接受，0 拒绝。最终结果须再查询对应状态。

**状态判读**　轮询 hex_mocap_get_r_capture_info；失败时以 hex_mocap_get_r_capture_diagnostic 的 stage 和 reason 定位。[R 状态](SDK_STATUS.zh-CN.md#HexMocapRCaptureState)、[R 诊断原因](SDK_STATUS.zh-CN.md#HexMocapRDiagnosticReason)。

<a id="m-hex_partner_api"></a>
## 连接、事件与流控制

[声明头文件](library/include/hex_glove/hex_partner_api.h)

[hex_partner_config_init](#hex_partner_config_init) · [hex_partner_connect](#hex_partner_connect) · [hex_partner_create](#hex_partner_create) · [hex_partner_create_wired](#hex_partner_create_wired) · [hex_partner_destroy](#hex_partner_destroy) · [hex_partner_disconnect](#hex_partner_disconnect) · [hex_partner_get_event](#hex_partner_get_event) · [hex_partner_get_status](#hex_partner_get_status) · [hex_partner_get_timing](#hex_partner_get_timing) · [hex_partner_stream_control](#hex_partner_stream_control) · [hex_partner_tick](#hex_partner_tick)

<a id="hex_partner_config_init"></a>
### `hex_partner_config_init`

初始化接入控制器配置。

```c
int hex_partner_config_init(HexPartnerConfig* config);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `config` | `HexPartnerConfig*` | 输出 | 端口选择、自动连接、超时和档案策略。调用前为带 struct_size 的结构填写 sizeof(*config)；成功后读取。 |

**返回值**　1 表示操作成功，0 表示操作失败。

**状态判读**　本次调用的结果由上列返回值表示。

<a id="hex_partner_connect"></a>
### `hex_partner_connect`

启动异步连接。

```c
int hex_partner_connect(HexPartnerHandle handle, int64_t monotonic_ms);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `handle` | `HexPartnerHandle` | 输入 | 连接控制器句柄，由调用者持有。 |
| `monotonic_ms` | `int64_t` | 输入 | 调用者的单调时钟毫秒值，同一会话后续调用保持非递减。 |

**返回值**　1 请求已接受，0 拒绝。最终结果须再查询对应状态。

**状态判读**　连接进度看 hex_partner_get_status 的 phase；操作完成看 operation_state，失败再看 operation_error 或 last_error。[连接阶段](SDK_STATUS.zh-CN.md#HexPartnerPhase)、[操作结果](SDK_STATUS.zh-CN.md#HexPartnerOperationState)、[错误码](SDK_STATUS.zh-CN.md#HexPartnerError)。

<a id="hex_partner_create"></a>
### `hex_partner_create`

创建单接收器控制器。

```c
HexPartnerHandle hex_partner_create(HexGloveHandle glove, HexMocapHandle mocap, HexExternalHandle external, const HexPartnerConfig* config);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `glove` | `HexGloveHandle` | 输入 | 手套句柄，由调用者持有。 |
| `mocap` | `HexMocapHandle` | 输入 | 动捕句柄，由调用者持有。 |
| `external` | `HexExternalHandle` | 输入 | 可传 NULL。正式 Qt 程序使用 NULL；公开版由 partner 管理连接。 |
| `config` | `const HexPartnerConfig*` | 输入 | 端口选择、自动连接、超时和档案策略。传入已初始化、与本版布局一致的数据。 |

**返回值**　非空为新句柄。NULL 表示未创建，检查传入配置、资源或文件。成功后须释放句柄。

**状态判读**　连接进度看 hex_partner_get_status 的 phase；操作完成看 operation_state，失败再看 operation_error 或 last_error。[连接阶段](SDK_STATUS.zh-CN.md#HexPartnerPhase)、[操作结果](SDK_STATUS.zh-CN.md#HexPartnerOperationState)、[错误码](SDK_STATUS.zh-CN.md#HexPartnerError)。

<a id="hex_partner_create_wired"></a>
### `hex_partner_create_wired`

创建双有线控制器。

```c
HexPartnerHandle hex_partner_create_wired(HexGloveHandle glove, HexMocapHandle mocap, HexExternalHandle external, const HexPartnerConfig* config, const char* left_port, const char* right_port);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `glove` | `HexGloveHandle` | 输入 | 手套句柄，由调用者持有。 |
| `mocap` | `HexMocapHandle` | 输入 | 动捕句柄，由调用者持有。 |
| `external` | `HexExternalHandle` | 输入 | 可传 NULL。正式 Qt 程序使用 NULL；公开版由 partner 管理连接。 |
| `config` | `const HexPartnerConfig*` | 输入 | 端口选择、自动连接、超时和档案策略。传入已初始化、与本版布局一致的数据。 |
| `left_port` | `const char*` | 输入 | 左手有线端口名，UTF-8、NUL 结尾，须与右路不同。 |
| `right_port` | `const char*` | 输入 | 右手有线端口名，UTF-8、NUL 结尾，须与左路不同。 |

**返回值**　非空为新句柄。NULL 表示未创建，检查传入配置、资源或文件。成功后须释放句柄。

**状态判读**　连接进度看 hex_partner_get_status 的 phase；操作完成看 operation_state，失败再看 operation_error 或 last_error。[连接阶段](SDK_STATUS.zh-CN.md#HexPartnerPhase)、[操作结果](SDK_STATUS.zh-CN.md#HexPartnerOperationState)、[错误码](SDK_STATUS.zh-CN.md#HexPartnerError)。

<a id="hex_partner_destroy"></a>
### `hex_partner_destroy`

释放接入控制器。

```c
void hex_partner_destroy(HexPartnerHandle handle);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `handle` | `HexPartnerHandle` | 输入 | 连接控制器句柄，由调用者持有。调用后该句柄失效。 |

**返回值**　void，无返回值。

**状态判读**　释放完成后停用该句柄；该函数没有后续可查询的句柄状态。

<a id="hex_partner_disconnect"></a>
### `hex_partner_disconnect`

断开设备并停止重连。

```c
int hex_partner_disconnect(HexPartnerHandle handle);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `handle` | `HexPartnerHandle` | 输入 | 连接控制器句柄，由调用者持有。 |

**返回值**　1 表示操作成功，0 表示操作失败。

**状态判读**　连接进度看 hex_partner_get_status 的 phase；操作完成看 operation_state，失败再看 operation_error 或 last_error。[连接阶段](SDK_STATUS.zh-CN.md#HexPartnerPhase)、[操作结果](SDK_STATUS.zh-CN.md#HexPartnerOperationState)、[错误码](SDK_STATUS.zh-CN.md#HexPartnerError)。

<a id="hex_partner_get_event"></a>
### `hex_partner_get_event`

读取指定序号后的首个事件。

```c
int hex_partner_get_event(HexPartnerHandle handle, uint32_t after_sequence, HexPartnerEvent* output);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `handle` | `HexPartnerHandle` | 输入 | 连接控制器句柄，由调用者持有。 |
| `after_sequence` | `uint32_t` | 输入 | 上次已处理的事件序号，新会话从 0 开始。 |
| `output` | `HexPartnerEvent*` | 输出 | 事件序号、事件类型及该事件的错误码。调用前为带 struct_size 的结构填写 sizeof(*output)；成功后读取。 |

**返回值**　1 取得事件，2 暂无更新，0 调用失败。保存已处理的事件序号。

**状态判读**　以 after_sequence 轮询，只有返回 1 才读取 output 并推进游标。[事件码](SDK_STATUS.zh-CN.md#HexPartnerEventKind)、[错误码](SDK_STATUS.zh-CN.md#HexPartnerError)。

<a id="hex_partner_get_status"></a>
### `hex_partner_get_status`

读取连接、操作和错误状态。

```c
int hex_partner_get_status(HexPartnerHandle handle, HexPartnerStatus* output);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `handle` | `HexPartnerHandle` | 输入 | 连接控制器句柄，由调用者持有。 |
| `output` | `HexPartnerStatus*` | 输出 | 连接阶段、手掩码、最近操作及错误。调用前为带 struct_size 的结构填写 sizeof(*output)；成功后读取。 |

**返回值**　1 表示操作成功，0 表示操作失败。调用失败时不要使用本次输出。

**状态判读**　连接进度看 hex_partner_get_status 的 phase；操作完成看 operation_state，失败再看 operation_error 或 last_error。[连接阶段](SDK_STATUS.zh-CN.md#HexPartnerPhase)、[操作结果](SDK_STATUS.zh-CN.md#HexPartnerOperationState)、[错误码](SDK_STATUS.zh-CN.md#HexPartnerError)。

<a id="hex_partner_get_timing"></a>
### `hex_partner_get_timing`

读取到帧时间与数据年龄。

```c
int hex_partner_get_timing(HexPartnerHandle handle, HexPartnerTiming* output);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `handle` | `HexPartnerHandle` | 输入 | 连接控制器句柄，由调用者持有。 |
| `output` | `HexPartnerTiming*` | 输出 | 连接与每手数据的时间统计。调用前为带 struct_size 的结构填写 sizeof(*output)；成功后读取。 |

**返回值**　1 表示操作成功，0 表示操作失败。调用失败时不要使用本次输出。

**状态判读**　连接进度看 hex_partner_get_status 的 phase；操作完成看 operation_state，失败再看 operation_error 或 last_error。[连接阶段](SDK_STATUS.zh-CN.md#HexPartnerPhase)、[操作结果](SDK_STATUS.zh-CN.md#HexPartnerOperationState)、[错误码](SDK_STATUS.zh-CN.md#HexPartnerError)。

<a id="hex_partner_stream_control"></a>
### `hex_partner_stream_control`

写入开始或停止发流指令。

```c
int hex_partner_stream_control(HexPartnerHandle handle, int start);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `handle` | `HexPartnerHandle` | 输入 | 连接控制器句柄，由调用者持有。 |
| `start` | `int` | 输入 | 0 请求停止流、1 请求开始流。 |

**返回值**　1 已写入流控制命令；0 请求被拒或写入失败。开流后等待 STREAMING 或新帧掩码，停流后检查 STREAM_PAUSED。

**状态判读**　连接进度看 hex_partner_get_status 的 phase；操作完成看 operation_state，失败再看 operation_error 或 last_error。[连接阶段](SDK_STATUS.zh-CN.md#HexPartnerPhase)、[操作结果](SDK_STATUS.zh-CN.md#HexPartnerOperationState)、[错误码](SDK_STATUS.zh-CN.md#HexPartnerError)。

<a id="hex_partner_tick"></a>
### `hex_partner_tick`

按单调毫秒推进接入控制器。

```c
int hex_partner_tick(HexPartnerHandle handle, int64_t monotonic_ms);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `handle` | `HexPartnerHandle` | 输入 | 连接控制器句柄，由调用者持有。 |
| `monotonic_ms` | `int64_t` | 输入 | 调用者的单调时钟毫秒值，同一会话后续调用保持非递减。 |

**返回值**　1 表示操作成功，0 表示操作失败。

**状态判读**　连接进度看 hex_partner_get_status 的 phase；操作完成看 operation_state，失败再看 operation_error 或 last_error。[连接阶段](SDK_STATUS.zh-CN.md#HexPartnerPhase)、[操作结果](SDK_STATUS.zh-CN.md#HexPartnerOperationState)、[错误码](SDK_STATUS.zh-CN.md#HexPartnerError)。

<a id="m-hex_pipeline_api"></a>
## 解算流程与角度读数

[声明头文件](library/include/hex_glove/hex_pipeline_api.h)

[hex_mocap_calibrate_angles](#hex_mocap_calibrate_angles) · [hex_mocap_get_angle_neutral](#hex_mocap_get_angle_neutral) · [hex_mocap_get_driver_display_pose](#hex_mocap_get_driver_display_pose) · [hex_mocap_get_pipeline_config](#hex_mocap_get_pipeline_config) · [hex_mocap_get_pipeline_state](#hex_mocap_get_pipeline_state) · [hex_mocap_get_precise_angles](#hex_mocap_get_precise_angles) · [hex_mocap_get_readout_angles](#hex_mocap_get_readout_angles) · [hex_mocap_get_source_skeleton_definition](#hex_mocap_get_source_skeleton_definition) · [hex_mocap_load_unity_json](#hex_mocap_load_unity_json) · [hex_mocap_set_pipeline_config](#hex_mocap_set_pipeline_config) · [hex_mocap_set_source_skeleton_definition](#hex_mocap_set_source_skeleton_definition)

<a id="hex_mocap_calibrate_angles"></a>
### `hex_mocap_calibrate_angles`

标定会话角度。

```c
int hex_mocap_calibrate_angles(HexMocapHandle handle,int hand_mask);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `handle` | `HexMocapHandle` | 输入 | 动捕句柄，由调用者持有。 |
| `hand_mask` | `int` | 输入 | 参与操作的手，1 左、2 右、3 双手。 |

**返回值**　1 表示操作成功，0 表示操作失败。

**状态判读**　本次调用的结果由上列返回值表示。

<a id="hex_mocap_get_angle_neutral"></a>
### `hex_mocap_get_angle_neutral`

读取角度零位及物理限位参考。

```c
int hex_mocap_get_angle_neutral(HexMocapHandle handle,int hand,HexAnglesNeutral* neutral);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `handle` | `HexMocapHandle` | 输入 | 动捕句柄，由调用者持有。 |
| `hand` | `int` | 输入 | 手侧，0 左手、1 右手。 |
| `neutral` | `HexAnglesNeutral*` | 输出 | 该手关节角的中立参考。调用前为带 struct_size 的结构填写 sizeof(*neutral)；成功后读取。 |

**返回值**　1 取得结果。0 表示未取得结果，可能是缺少有效数据、条件尚未满足或参数被拒绝。先核对输入，再读取相应状态。

**状态判读**　本次调用的结果由上列返回值表示。

<a id="hex_mocap_get_driver_display_pose"></a>
### `hex_mocap_get_driver_display_pose`

读取驱动源显示姿态。

```c
int hex_mocap_get_driver_display_pose(HexMocapHandle handle,int hand,HexMocapDisplayPose* pose);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `handle` | `HexMocapHandle` | 输入 | 动捕句柄，由调用者持有。 |
| `hand` | `int` | 输入 | 手侧，0 左手、1 右手。 |
| `pose` | `HexMocapDisplayPose*` | 输出 | 21 节点局部与世界姿态，读取前检查 valid_mask / tracked_mask。调用前为带 struct_size 的结构填写 sizeof(*pose)；成功后读取。 |

**返回值**　1 取得结果。0 表示未取得结果，可能是缺少有效数据、条件尚未满足或参数被拒绝。先核对输入，再读取相应状态。

**状态判读**　valid_mask 按 21 个显示节点置位。实时数据用 tracked_mask 判断跟踪，缓存读取成功也要核对时间戳。

<a id="hex_mocap_get_pipeline_config"></a>
### `hex_mocap_get_pipeline_config`

读取管线配置。

```c
int hex_mocap_get_pipeline_config(HexMocapHandle handle,int hand,HexMocapPipelineConfig* config);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `handle` | `HexMocapHandle` | 输入 | 动捕句柄，由调用者持有。 |
| `hand` | `int` | 输入 | 手侧，0 左手、1 右手。 |
| `config` | `HexMocapPipelineConfig*` | 输出 | 当前手解算阶段和参数。调用前为带 struct_size 的结构填写 sizeof(*config)；成功后读取。 |

**返回值**　1 表示操作成功，0 表示操作失败。调用失败时不要使用本次输出。

**状态判读**　hex_mocap_get_pipeline_state 的 applied_mask 和 failed_mask 按阶段逐位解读。[解算阶段位](SDK_STATUS.zh-CN.md#HexMocapPipelineStage)。

<a id="hex_mocap_get_pipeline_state"></a>
### `hex_mocap_get_pipeline_state`

读取管线运行状态。

```c
int hex_mocap_get_pipeline_state(HexMocapHandle handle,int hand,HexMocapPipelineState* state);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `handle` | `HexMocapHandle` | 输入 | 动捕句柄，由调用者持有。 |
| `hand` | `int` | 输入 | 手侧，0 左手、1 右手。 |
| `state` | `HexMocapPipelineState*` | 输出 | 解算就绪状态、已应用和失败阶段的位掩码。调用前为带 struct_size 的结构填写 sizeof(*state)；成功后读取。 |

**返回值**　1 表示操作成功，0 表示操作失败。调用失败时不要使用本次输出。

**状态判读**　hex_mocap_get_pipeline_state 的 applied_mask 和 failed_mask 按阶段逐位解读。[解算阶段位](SDK_STATUS.zh-CN.md#HexMocapPipelineStage)。

<a id="hex_mocap_get_precise_angles"></a>
### `hex_mocap_get_precise_angles`

读取控制用精确角度。

```c
int hex_mocap_get_precise_angles(HexMocapHandle handle,int hand,HexAnglesSnapshot* angles);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `handle` | `HexMocapHandle` | 输入 | 动捕句柄，由调用者持有。 |
| `hand` | `int` | 输入 | 手侧，0 左手、1 右手。 |
| `angles` | `HexAnglesSnapshot*` | 输出 | 逐指角度、有效掩码、零位状态及时间戳。调用前为带 struct_size 的结构填写 sizeof(*angles)；成功后读取。 |

**返回值**　1 取得结果。0 表示未取得结果，可能是缺少有效数据、条件尚未满足或参数被拒绝。先核对输入，再读取相应状态。

**状态判读**　结合输出的 calibrated 和 valid_mask 判断已校准和有效的数据。位索引以相应输出结构的定义为准。

<a id="hex_mocap_get_readout_angles"></a>
### `hex_mocap_get_readout_angles`

读取档案平掌参考下的界面角度。

```c
int hex_mocap_get_readout_angles(HexMocapHandle handle,int hand,HexAnglesSnapshot* angles);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `handle` | `HexMocapHandle` | 输入 | 动捕句柄，由调用者持有。 |
| `hand` | `int` | 输入 | 手侧，0 左手、1 右手。 |
| `angles` | `HexAnglesSnapshot*` | 输出 | 逐指角度、有效掩码、零位状态及时间戳。调用前为带 struct_size 的结构填写 sizeof(*angles)；成功后读取。 |

**返回值**　1 取得结果。0 表示未取得结果，可能是缺少有效数据、条件尚未满足或参数被拒绝。先核对输入，再读取相应状态。

**状态判读**　结合输出的 calibrated 和 valid_mask 判断已校准和有效的数据。位索引以相应输出结构的定义为准。

<a id="hex_mocap_get_source_skeleton_definition"></a>
### `hex_mocap_get_source_skeleton_definition`

读取源骨架。

```c
int hex_mocap_get_source_skeleton_definition(HexMocapHandle handle,int hand,HexMocapSkeletonDefinition* definition);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `handle` | `HexMocapHandle` | 输入 | 动捕句柄，由调用者持有。 |
| `hand` | `int` | 输入 | 手侧，0 左手、1 右手。 |
| `definition` | `HexMocapSkeletonDefinition*` | 输出 | 21 节点的父子关系和静止局部变换，位置为米、旋转为四元数。调用前为带 struct_size 的结构填写 sizeof(*definition)；成功后读取。 |

**返回值**　1 表示操作成功，0 表示操作失败。调用失败时不要使用本次输出。

**状态判读**　本次调用的结果由上列返回值表示。

<a id="hex_mocap_load_unity_json"></a>
### `hex_mocap_load_unity_json`

从文件加载 Unity JSON。

```c
int hex_mocap_load_unity_json(HexMocapHandle handle,const char* utf8_path);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `handle` | `HexMocapHandle` | 输入 | 动捕句柄，由调用者持有。 |
| `utf8_path` | `const char*` | 输入 | 要读取的文件路径，UTF-8 且以 NUL 结尾。 |

**返回值**　1 表示操作成功，0 表示操作失败。

**状态判读**　本次调用的结果由上列返回值表示。

<a id="hex_mocap_set_pipeline_config"></a>
### `hex_mocap_set_pipeline_config`

设置管线配置。

```c
int hex_mocap_set_pipeline_config(HexMocapHandle handle,int hand,const HexMocapPipelineConfig* config);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `handle` | `HexMocapHandle` | 输入 | 动捕句柄，由调用者持有。 |
| `hand` | `int` | 输入 | 手侧，0 左手、1 右手。 |
| `config` | `const HexMocapPipelineConfig*` | 输入 | 当前手解算阶段和参数。传入已初始化、与本版布局一致的数据。 |

**返回值**　1 表示操作成功，0 表示操作失败。

**状态判读**　hex_mocap_get_pipeline_state 的 applied_mask 和 failed_mask 按阶段逐位解读。[解算阶段位](SDK_STATUS.zh-CN.md#HexMocapPipelineStage)。

<a id="hex_mocap_set_source_skeleton_definition"></a>
### `hex_mocap_set_source_skeleton_definition`

设置源骨架。

```c
int hex_mocap_set_source_skeleton_definition(HexMocapHandle handle,int hand,const HexMocapSkeletonDefinition* definition);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `handle` | `HexMocapHandle` | 输入 | 动捕句柄，由调用者持有。 |
| `hand` | `int` | 输入 | 手侧，0 左手、1 右手。 |
| `definition` | `const HexMocapSkeletonDefinition*` | 输入 | 21 节点的父子关系和静止局部变换，位置为米、旋转为四元数。传入已初始化、与本版布局一致的数据。 |

**返回值**　1 表示操作成功，0 表示操作失败。

**状态判读**　设置结果由本次返回值表示，可调用 `hex_mocap_get_source_skeleton_definition` 读回生效配置。

<a id="m-hex_pressure_api"></a>
## 压力数据

[声明头文件](library/include/hex_glove/hex_pressure_api.h)

[hex_pressure_create](#hex_pressure_create) · [hex_pressure_destroy](#hex_pressure_destroy) · [hex_pressure_get_snapshot](#hex_pressure_get_snapshot)

<a id="hex_pressure_create"></a>
### `hex_pressure_create`

创建压力会话。

```c
HexPressureHandle hex_pressure_create(void);
```

无参数。

**返回值**　非空为新句柄。NULL 表示未创建，检查传入配置、资源或文件。成功后须释放句柄。

**状态判读**　本次调用的结果由上列返回值表示。

<a id="hex_pressure_destroy"></a>
### `hex_pressure_destroy`

释放压力会话。

```c
void hex_pressure_destroy(HexPressureHandle handle);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `handle` | `HexPressureHandle` | 输入 | 压力设备句柄，由调用者持有。调用后该句柄失效。 |

**返回值**　void，无返回值。

**状态判读**　释放完成后停用该句柄；该函数没有后续可查询的句柄状态。

<a id="hex_pressure_get_snapshot"></a>
### `hex_pressure_get_snapshot`

读取压力快照并检查 valid。

```c
int hex_pressure_get_snapshot(HexPressureHandle handle, int hand, HexPressureSnapshot* snapshot);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `handle` | `HexPressureHandle` | 输入 | 压力设备句柄，由调用者持有。 |
| `hand` | `int` | 输入 | 手侧，0 左手、1 右手。 |
| `snapshot` | `HexPressureSnapshot*` | 输出 | 该手压力快照，含 ADC、牛顿力值、有效位和序号。调用前为带 struct_size 的结构填写 sizeof(*snapshot)；成功后读取。 |

**返回值**　1 取得结果。0 表示未取得结果，可能是缺少有效数据、条件尚未满足或参数被拒绝。先核对输入，再读取相应状态。

**状态判读**　读取 snapshot.valid、connected、sequence 和 timestamp_ms，区分有效数据、在线状态和重复快照。[布尔字段](SDK_STATUS.zh-CN.md#booleans)。

<a id="m-hex_pressure_connection_api"></a>
## 压力连接

[声明头文件](library/include/hex_glove/hex_pressure_connection_api.h)

[hex_pressure_connection_config_init](#hex_pressure_connection_config_init) · [hex_pressure_connection_create](#hex_pressure_connection_create) · [hex_pressure_connection_destroy](#hex_pressure_connection_destroy) · [hex_pressure_connection_get_status](#hex_pressure_connection_get_status) · [hex_pressure_connection_start](#hex_pressure_connection_start) · [hex_pressure_connection_update](#hex_pressure_connection_update)

<a id="hex_pressure_connection_config_init"></a>
### `hex_pressure_connection_config_init`

初始化压力连接配置。

```c
int hex_pressure_connection_config_init(HexPressureConnectionConfig* config,int hand);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `config` | `HexPressureConnectionConfig*` | 输出 | 压力设备端口、重连、探测及超时配置。调用前为带 struct_size 的结构填写 sizeof(*config)；成功后读取。 |
| `hand` | `int` | 输入 | −1 接受任意手，0 左手、1 右手。 |

**返回值**　1 表示操作成功，0 表示操作失败。

**状态判读**　本次调用的结果由上列返回值表示。

<a id="hex_pressure_connection_create"></a>
### `hex_pressure_connection_create`

创建压力连接控制器。

```c
HexPressureConnectionHandle hex_pressure_connection_create(HexPressureHandle pressure);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `pressure` | `HexPressureHandle` | 输入 | 压力设备句柄，由调用者持有。 |

**返回值**　非空为新句柄。NULL 表示未创建，检查传入配置、资源或文件。成功后须释放句柄。

**状态判读**　连接进度看 hex_pressure_connection_get_status 的 state，故障原因看 last_error。[压力连接状态](SDK_STATUS.zh-CN.md#HexPressureConnectionState)、[压力错误码](SDK_STATUS.zh-CN.md#pressure-error)。

<a id="hex_pressure_connection_destroy"></a>
### `hex_pressure_connection_destroy`

释放压力连接控制器。

```c
void hex_pressure_connection_destroy(HexPressureConnectionHandle handle);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `handle` | `HexPressureConnectionHandle` | 输入 | 压力连接句柄，由调用者持有。调用后该句柄失效。 |

**返回值**　void，无返回值。

**状态判读**　释放完成后停用该句柄；该函数没有后续可查询的句柄状态。

<a id="hex_pressure_connection_get_status"></a>
### `hex_pressure_connection_get_status`

读取压力连接阶段与错误。

```c
int hex_pressure_connection_get_status(HexPressureConnectionHandle handle,HexPressureConnectionStatus* status);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `handle` | `HexPressureConnectionHandle` | 输入 | 压力连接句柄，由调用者持有。 |
| `status` | `HexPressureConnectionStatus*` | 输出 | 压力端口状态、last_error 和重试时间。调用前为带 struct_size 的结构填写 sizeof(*status)；成功后读取。 |

**返回值**　1 表示操作成功，0 表示操作失败。调用失败时不要使用本次输出。

**状态判读**　连接进度看 hex_pressure_connection_get_status 的 state，故障原因看 last_error。[压力连接状态](SDK_STATUS.zh-CN.md#HexPressureConnectionState)、[压力错误码](SDK_STATUS.zh-CN.md#pressure-error)。

<a id="hex_pressure_connection_start"></a>
### `hex_pressure_connection_start`

启动压力连接。

```c
int hex_pressure_connection_start(HexPressureConnectionHandle handle,const HexPressureConnectionConfig* config,uint64_t monotonic_ms);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `handle` | `HexPressureConnectionHandle` | 输入 | 压力连接句柄，由调用者持有。 |
| `config` | `const HexPressureConnectionConfig*` | 输入 | 压力设备端口、重连、探测及超时配置。传入已初始化、与本版布局一致的数据。 |
| `monotonic_ms` | `uint64_t` | 输入 | 调用者的单调时钟毫秒值，同一会话后续调用保持非递减。 |

**返回值**　1 请求已接受，0 拒绝。最终结果须再查询对应状态。

**状态判读**　连接进度看 hex_pressure_connection_get_status 的 state，故障原因看 last_error。[压力连接状态](SDK_STATUS.zh-CN.md#HexPressureConnectionState)、[压力错误码](SDK_STATUS.zh-CN.md#pressure-error)。

<a id="hex_pressure_connection_update"></a>
### `hex_pressure_connection_update`

推进压力发现、重连及收帧。

```c
int hex_pressure_connection_update(HexPressureConnectionHandle handle,uint64_t monotonic_ms);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `handle` | `HexPressureConnectionHandle` | 输入 | 压力连接句柄，由调用者持有。 |
| `monotonic_ms` | `uint64_t` | 输入 | 调用者的单调时钟毫秒值，同一会话后续调用保持非递减。 |

**返回值**　大于 0 为本次接收帧数；0 为本轮未产出帧（含等待或重连）；−1 表示句柄、时钟或更新异常。端口故障另外记录在连接状态中。

**状态判读**　连接进度看 hex_pressure_connection_get_status 的 state，故障原因看 last_error。[压力连接状态](SDK_STATUS.zh-CN.md#HexPressureConnectionState)、[压力错误码](SDK_STATUS.zh-CN.md#pressure-error)。

<a id="m-hex_recording_api"></a>
## 录制、回放与广播

[声明头文件](library/include/hex_glove/hex_recording_api.h)

[hex_broadcast_encode](#hex_broadcast_encode) · [hex_broadcast_encode_angles](#hex_broadcast_encode_angles) · [hex_broadcast_encode_ex](#hex_broadcast_encode_ex) · [hex_recording_append_frame](#hex_recording_append_frame) · [hex_recording_capture_frame](#hex_recording_capture_frame) · [hex_recording_destroy](#hex_recording_destroy) · [hex_recording_get_info](#hex_recording_get_info) · [hex_recording_get_last_error](#hex_recording_get_last_error) · [hex_recording_open](#hex_recording_open) · [hex_recording_stop](#hex_recording_stop) · [hex_replay_close](#hex_replay_close) · [hex_replay_export_csv](#hex_replay_export_csv) · [hex_replay_get_info](#hex_replay_get_info) · [hex_replay_get_state](#hex_replay_get_state) · [hex_replay_open](#hex_replay_open) · [hex_replay_pause](#hex_replay_pause) · [hex_replay_play](#hex_replay_play) · [hex_replay_read_frame](#hex_replay_read_frame) · [hex_replay_seek_time](#hex_replay_seek_time) · [hex_replay_set_speed](#hex_replay_set_speed) · [hex_replay_tick](#hex_replay_tick)

<a id="hex_broadcast_encode"></a>
### `hex_broadcast_encode`

编码姿态广播。

```c
uint32_t hex_broadcast_encode(const HexRecordingFrame* frame, uint32_t format, char* output, uint32_t capacity);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `frame` | `const HexRecordingFrame*` | 输入 | 原始输入、骨架、关节角、显示有效位和 UTC 毫秒时间。传入已初始化、与本版布局一致的数据。 |
| `format` | `uint32_t` | 输入 | 录制帧的编码格式，1 四元数、2 位置、3 姿态、4 SDK 角度。 |
| `output` | `char*` | 输出 | 接收 UTF-8 文本，先查容量时传 NULL 并将 capacity 置 0。 |
| `capacity` | `uint32_t` | 输入 | 输出缓冲区可写字节数，包含末尾 NUL 的空间。先查长度时传 0。 |

**返回值**　大于 0 为所需字节数，含末尾 NUL；小于所需容量时不复制文本，按所需长度重试。0 表示编码失败。

**状态判读**　按返回字节数分配缓冲区，成功后才取出编码结果。编码失败可读取 hex_recording_get_last_error。

<a id="hex_broadcast_encode_angles"></a>
### `hex_broadcast_encode_angles`

编码精确角度广播。

```c
uint32_t hex_broadcast_encode_angles(const HexAnglesSnapshot* left,const HexAnglesSnapshot* right,uint64_t frame_index,int64_t utc_ms,char* output,uint32_t capacity);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `left` | `const HexAnglesSnapshot*` | 输入 | 可选的左手精确角度快照；传 NULL 时该手按零值编码。 |
| `right` | `const HexAnglesSnapshot*` | 输入 | 可选的右手精确角度快照；传 NULL 时该手按零值编码。 |
| `frame_index` | `uint64_t` | 输入 | 写入精确角度消息的帧索引。 |
| `utc_ms` | `int64_t` | 输入 | UTC Unix 毫秒时间戳，须大于 0。 |
| `output` | `char*` | 输出 | 接收 UTF-8 文本，先查容量时传 NULL 并将 capacity 置 0。 |
| `capacity` | `uint32_t` | 输入 | 输出缓冲区可写字节数，包含末尾 NUL 的空间。先查长度时传 0。 |

**返回值**　大于 0 为所需字节数，含末尾 NUL；小于所需容量时不复制文本，按所需长度重试。0 表示编码失败。

**状态判读**　按返回字节数分配缓冲区，成功后才取出编码结果。编码失败可读取 hex_recording_get_last_error。

<a id="hex_broadcast_encode_ex"></a>
### `hex_broadcast_encode_ex`

编码带序号及帧率的姿态广播。

```c
uint32_t hex_broadcast_encode_ex(const HexRecordingFrame* frame, uint32_t format, uint64_t packet_sequence, uint32_t target_fps, char* output, uint32_t capacity);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `frame` | `const HexRecordingFrame*` | 输入 | 原始输入、骨架、关节角、显示有效位和 UTC 毫秒时间。传入已初始化、与本版布局一致的数据。 |
| `format` | `uint32_t` | 输入 | 录制帧的编码格式，1 四元数、2 位置、3 姿态、4 SDK 角度。 |
| `packet_sequence` | `uint64_t` | 输入 | 调用者提供的数据包序号，须大于 0。 |
| `target_fps` | `uint32_t` | 输入 | 写入数据包的目标帧率，1–300 帧/秒。 |
| `output` | `char*` | 输出 | 接收 UTF-8 文本，先查容量时传 NULL 并将 capacity 置 0。 |
| `capacity` | `uint32_t` | 输入 | 输出缓冲区可写字节数，包含末尾 NUL 的空间。先查长度时传 0。 |

**返回值**　大于 0 为所需字节数，含末尾 NUL；小于所需容量时不复制文本，按所需长度重试。0 表示编码失败。

**状态判读**　按返回字节数分配缓冲区，成功后才取出编码结果。编码失败可读取 hex_recording_get_last_error。

<a id="hex_recording_append_frame"></a>
### `hex_recording_append_frame`

原样追加时间递增的录制帧。

```c
int hex_recording_append_frame(HexRecordingHandle recording, const HexRecordingFrame* frame);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `recording` | `HexRecordingHandle` | 输入 | 录制句柄，由调用者持有。 |
| `frame` | `const HexRecordingFrame*` | 输入 | 原始输入、骨架、关节角、显示有效位和 UTC 毫秒时间。传入已初始化、与本版布局一致的数据。 |

**返回值**　1 表示操作成功，0 表示操作失败。

**状态判读**　使用 hex_recording_get_info 查看 closed 和 failed；失败时用 hex_recording_get_last_error 读取错误文本。[录制字段](SDK_STATUS.zh-CN.md#playback)。

<a id="hex_recording_capture_frame"></a>
### `hex_recording_capture_frame`

采集手套原始数据、姿态和角度。

```c
int hex_recording_capture_frame(HexMocapHandle mocap, int64_t utc_timestamp_ms, HexRecordingFrame* frame);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `mocap` | `HexMocapHandle` | 输入 | 动捕句柄，由调用者持有。 |
| `utc_timestamp_ms` | `int64_t` | 输入 | 调用者提供的 UTC Unix 毫秒时间戳。 |
| `frame` | `HexRecordingFrame*` | 输出 | 原始输入、骨架、关节角、显示有效位和 UTC 毫秒时间。调用前为带 struct_size 的结构填写 sizeof(*frame)；成功后读取。 |

**返回值**　1 表示操作成功，0 表示操作失败。

**状态判读**　使用 hex_recording_get_info 查看 closed 和 failed；失败时用 hex_recording_get_last_error 读取错误文本。[录制字段](SDK_STATUS.zh-CN.md#playback)。

<a id="hex_recording_destroy"></a>
### `hex_recording_destroy`

释放录制器。

```c
void hex_recording_destroy(HexRecordingHandle recording);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `recording` | `HexRecordingHandle` | 输入 | 录制句柄，由调用者持有。调用后该句柄失效。 |

**返回值**　void，无返回值。

**状态判读**　释放完成后停用该句柄；该函数没有后续可查询的句柄状态。

<a id="hex_recording_get_info"></a>
### `hex_recording_get_info`

读取录制时长和帧数。

```c
int hex_recording_get_info(HexRecordingHandle recording, HexRecordingInfo* info);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `recording` | `HexRecordingHandle` | 输入 | 录制句柄，由调用者持有。 |
| `info` | `HexRecordingInfo*` | 输出 | 录制格式、帧数、起止时间、closed 和 failed 状态。调用前为带 struct_size 的结构填写 sizeof(*info)；成功后读取。 |

**返回值**　1 表示操作成功，0 表示操作失败。调用失败时不要使用本次输出。

**状态判读**　使用 hex_recording_get_info 查看 closed 和 failed；失败时用 hex_recording_get_last_error 读取错误文本。[录制字段](SDK_STATUS.zh-CN.md#playback)。

<a id="hex_recording_get_last_error"></a>
### `hex_recording_get_last_error`

读取录制、动画或广播模块最近的错误文字。

```c
uint32_t hex_recording_get_last_error(char* output, uint32_t capacity);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `output` | `char*` | 输出 | 接收 UTF-8 文本，先查容量时传 NULL 并将 capacity 置 0。 |
| `capacity` | `uint32_t` | 输入 | 输出缓冲区可写字节数，包含末尾 NUL 的空间。先查长度时传 0。 |

**返回值**　返回错误文本所需字节数，含末尾 NUL；容量不足时按返回值重新分配。空错误字符串也需要 1 字节。

**状态判读**　本次调用的结果由上列返回值表示。

<a id="hex_recording_open"></a>
### `hex_recording_open`

新建 HXR 文件并写入元数据。

```c
HexRecordingHandle hex_recording_open(const char* path_utf8, const char* metadata_utf8, const void* profile, uint32_t profile_bytes);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `path_utf8` | `const char*` | 输入 | 目标文件路径，UTF-8 且以 NUL 结尾。 |
| `metadata_utf8` | `const char*` | 输入 | 可选的 UTF-8 元数据文本，NUL 结尾，最多 64 KiB；可传 NULL。 |
| `profile` | `const void*` | 输入 | 可选的初始档案二进制缓冲区；无档案时传 NULL，profile_bytes 置 0。 |
| `profile_bytes` | `uint32_t` | 输入 | 初始档案的字节数，大于 0 时 profile 必须有效。 |

**返回值**　非空为新句柄。NULL 表示未创建，检查传入配置、资源或文件。成功后须释放句柄。

**状态判读**　使用 hex_recording_get_info 查看 closed 和 failed；失败时用 hex_recording_get_last_error 读取错误文本。[录制字段](SDK_STATUS.zh-CN.md#playback)。

<a id="hex_recording_stop"></a>
### `hex_recording_stop`

结束录制并写入尾部。

```c
int hex_recording_stop(HexRecordingHandle recording);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `recording` | `HexRecordingHandle` | 输入 | 录制句柄，由调用者持有。 |

**返回值**　1 表示操作成功，0 表示操作失败。

**状态判读**　使用 hex_recording_get_info 查看 closed 和 failed；失败时用 hex_recording_get_last_error 读取错误文本。[录制字段](SDK_STATUS.zh-CN.md#playback)。

<a id="hex_replay_close"></a>
### `hex_replay_close`

关闭回放。

```c
void hex_replay_close(HexReplayHandle replay);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `replay` | `HexReplayHandle` | 输入 | 回放句柄，由调用者持有。调用后该句柄失效。 |

**返回值**　void，无返回值。

**状态判读**　释放完成后停用该句柄；该函数没有后续可查询的句柄状态。

<a id="hex_replay_export_csv"></a>
### `hex_replay_export_csv`

导出回放 CSV。

```c
int hex_replay_export_csv(HexReplayHandle replay, const char* path_utf8);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `replay` | `HexReplayHandle` | 输入 | 回放句柄，由调用者持有。 |
| `path_utf8` | `const char*` | 输入 | 目标文件路径，UTF-8 且以 NUL 结尾。 |

**返回值**　1 表示操作成功，0 表示操作失败。

**状态判读**　文件或导出调用失败时读取 hex_recording_get_last_error。播放状态由对应的 get_state 返回，playing / ended / loop 分别表示播放、到达结尾和循环。[播放字段](SDK_STATUS.zh-CN.md#playback)。

<a id="hex_replay_get_info"></a>
### `hex_replay_get_info`

读取回放文件信息。

```c
int hex_replay_get_info(HexReplayHandle replay, HexRecordingInfo* info);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `replay` | `HexReplayHandle` | 输入 | 回放句柄，由调用者持有。 |
| `info` | `HexRecordingInfo*` | 输出 | 录制格式、帧数、起止时间、closed 和 failed 状态。调用前为带 struct_size 的结构填写 sizeof(*info)；成功后读取。 |

**返回值**　1 表示操作成功，0 表示操作失败。调用失败时不要使用本次输出。

**状态判读**　文件或导出调用失败时读取 hex_recording_get_last_error。播放状态由对应的 get_state 返回，playing / ended / loop 分别表示播放、到达结尾和循环。[播放字段](SDK_STATUS.zh-CN.md#playback)。

<a id="hex_replay_get_state"></a>
### `hex_replay_get_state`

读取回放状态。

```c
int hex_replay_get_state(HexReplayHandle replay, HexReplayState* state);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `replay` | `HexReplayHandle` | 输入 | 回放句柄，由调用者持有。 |
| `state` | `HexReplayState*` | 输出 | 播放位置 position_ms、帧索引、倍速及 playing / ended / loop。调用前为带 struct_size 的结构填写 sizeof(*state)；成功后读取。 |

**返回值**　1 表示操作成功，0 表示操作失败。调用失败时不要使用本次输出。

**状态判读**　文件或导出调用失败时读取 hex_recording_get_last_error。播放状态由对应的 get_state 返回，playing / ended / loop 分别表示播放、到达结尾和循环。[播放字段](SDK_STATUS.zh-CN.md#playback)。

<a id="hex_replay_open"></a>
### `hex_replay_open`

校验并打开 HXR 回放。

```c
HexReplayHandle hex_replay_open(const char* path_utf8);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `path_utf8` | `const char*` | 输入 | 要读取的文件路径，UTF-8 且以 NUL 结尾。 |

**返回值**　非空为新句柄。NULL 表示未创建，检查传入配置、资源或文件。成功后须释放句柄。

**状态判读**　文件或导出调用失败时读取 hex_recording_get_last_error。播放状态由对应的 get_state 返回，playing / ended / loop 分别表示播放、到达结尾和循环。[播放字段](SDK_STATUS.zh-CN.md#playback)。

<a id="hex_replay_pause"></a>
### `hex_replay_pause`

暂停回放。

```c
int hex_replay_pause(HexReplayHandle replay);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `replay` | `HexReplayHandle` | 输入 | 回放句柄，由调用者持有。 |

**返回值**　1 表示操作成功，0 表示操作失败。

**状态判读**　文件或导出调用失败时读取 hex_recording_get_last_error。播放状态由对应的 get_state 返回，playing / ended / loop 分别表示播放、到达结尾和循环。[播放字段](SDK_STATUS.zh-CN.md#playback)。

<a id="hex_replay_play"></a>
### `hex_replay_play`

开始或继续回放。

```c
int hex_replay_play(HexReplayHandle replay, int loop);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `replay` | `HexReplayHandle` | 输入 | 回放句柄，由调用者持有。 |
| `loop` | `int` | 输入 | 0 单次播放、1 循环播放。 |

**返回值**　1 表示操作成功，0 表示操作失败。

**状态判读**　文件或导出调用失败时读取 hex_recording_get_last_error。播放状态由对应的 get_state 返回，playing / ended / loop 分别表示播放、到达结尾和循环。[播放字段](SDK_STATUS.zh-CN.md#playback)。

<a id="hex_replay_read_frame"></a>
### `hex_replay_read_frame`

按索引读取录制帧。

```c
int hex_replay_read_frame(HexReplayHandle replay, uint64_t index, HexRecordingFrame* frame);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `replay` | `HexReplayHandle` | 输入 | 回放句柄，由调用者持有。 |
| `index` | `uint64_t` | 输入 | 从 0 开始的帧索引，须小于该文件的 frame_count。 |
| `frame` | `HexRecordingFrame*` | 输出 | 原始输入、骨架、关节角、显示有效位和 UTC 毫秒时间。调用前为带 struct_size 的结构填写 sizeof(*frame)；成功后读取。 |

**返回值**　1 表示操作成功，0 表示操作失败。

**状态判读**　文件或导出调用失败时读取 hex_recording_get_last_error。播放状态由对应的 get_state 返回，playing / ended / loop 分别表示播放、到达结尾和循环。[播放字段](SDK_STATUS.zh-CN.md#playback)。

<a id="hex_replay_seek_time"></a>
### `hex_replay_seek_time`

按毫秒定位回放。

```c
int hex_replay_seek_time(HexReplayHandle replay, double position_ms);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `replay` | `HexReplayHandle` | 输入 | 回放句柄，由调用者持有。 |
| `position_ms` | `double` | 输入 | 相对于首帧的位置，单位毫秒。 |

**返回值**　1 表示操作成功，0 表示操作失败。

**状态判读**　文件或导出调用失败时读取 hex_recording_get_last_error。播放状态由对应的 get_state 返回，playing / ended / loop 分别表示播放、到达结尾和循环。[播放字段](SDK_STATUS.zh-CN.md#playback)。

<a id="hex_replay_set_speed"></a>
### `hex_replay_set_speed`

设置回放速度。

```c
int hex_replay_set_speed(HexReplayHandle replay, double speed);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `replay` | `HexReplayHandle` | 输入 | 回放句柄，由调用者持有。 |
| `speed` | `double` | 输入 | 播放倍速，有限值 0.05–16，1 为原速。 |

**返回值**　1 表示操作成功，0 表示操作失败。

**状态判读**　文件或导出调用失败时读取 hex_recording_get_last_error。播放状态由对应的 get_state 返回，playing / ended / loop 分别表示播放、到达结尾和循环。[播放字段](SDK_STATUS.zh-CN.md#playback)。

<a id="hex_replay_tick"></a>
### `hex_replay_tick`

推进回放并读取当前帧。

```c
int hex_replay_tick(HexReplayHandle replay, double elapsed_seconds, HexRecordingFrame* frame);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `replay` | `HexReplayHandle` | 输入 | 回放句柄，由调用者持有。 |
| `elapsed_seconds` | `double` | 输入 | 从上次推进以来的秒数，有限值 0–3600。 |
| `frame` | `HexRecordingFrame*` | 输出 | 原始输入、骨架、关节角、显示有效位和 UTC 毫秒时间。调用前为带 struct_size 的结构填写 sizeof(*frame)；成功后读取。 |

**返回值**　1 表示操作成功，0 表示操作失败。

**状态判读**　文件或导出调用失败时读取 hex_recording_get_last_error。播放状态由对应的 get_state 返回，playing / ended / loop 分别表示播放、到达结尾和循环。[播放字段](SDK_STATUS.zh-CN.md#playback)。

<a id="m-hex_runtime_api"></a>
## 设备命令与运行策略

[声明头文件](library/include/hex_glove/hex_runtime_api.h)

[hex_glove_get_device_id](#hex_glove_get_device_id) · [hex_glove_get_hardware_info](#hex_glove_get_hardware_info) · [hex_glove_list_ports](#hex_glove_list_ports) · [hex_glove_send_command](#hex_glove_send_command) · [hex_mocap_get_runtime_policy](#hex_mocap_get_runtime_policy) · [hex_mocap_set_runtime_policy](#hex_mocap_set_runtime_policy)

<a id="hex_glove_get_device_id"></a>
### `hex_glove_get_device_id`

读取六位设备编号。

```c
int hex_glove_get_device_id(HexGloveHandle handle,char* output,uint32_t capacity);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `handle` | `HexGloveHandle` | 输入 | 手套句柄，由调用者持有。 |
| `output` | `char*` | 输出 | 6 位 ASCII 设备 ID 加末尾 NUL。 |
| `capacity` | `uint32_t` | 输入 | 设备 ID 输出缓冲区容量，至少 7 字节。 |

**返回值**　1 取得结果。0 表示未取得结果，可能是缺少有效数据、条件尚未满足或参数被拒绝。先核对输入，再读取相应状态。

**状态判读**　本次调用的结果由上列返回值表示。

<a id="hex_glove_get_hardware_info"></a>
### `hex_glove_get_hardware_info`

读取已解析硬件信息。

```c
int hex_glove_get_hardware_info(HexGloveHandle handle,int hand,HexGloveHardwareInfo* info);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `handle` | `HexGloveHandle` | 输入 | 手套句柄，由调用者持有。 |
| `hand` | `int` | 输入 | 手侧，0 左手、1 右手。 |
| `info` | `HexGloveHardwareInfo*` | 输出 | 每只手的硬件信息、有效标志和传感器数量。调用前为带 struct_size 的结构填写 sizeof(*info)；成功后读取。 |

**返回值**　1 表示操作成功，0 表示操作失败。调用失败时不要使用本次输出。

**状态判读**　读取 info.valid，再检查传感器标定等级和 all_sys_mag_ready。[布尔标记和标定等级](SDK_STATUS.zh-CN.md#booleans)。

<a id="hex_glove_list_ports"></a>
### `hex_glove_list_ports`

枚举串口并返回端口列表。

```c
int hex_glove_list_ports(char* buffer,uint32_t capacity,uint32_t* required);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `buffer` | `char*` | 输出 | 端口名称列表，UTF-8，按换行分隔。传 NULL 且 capacity=0 查询长度。 |
| `capacity` | `uint32_t` | 输入 | 输出缓冲区可写字节数，包含末尾 NUL 的空间。先查长度时传 0。 |
| `required` | `uint32_t*` | 输出 | 必须提供，接收换行分隔的端口列表所需字节数，含末尾 NUL。 |

**返回值**　1 已取得列表或所需长度；0 参数不合约定、容量不足或枚举失败。没有端口时列表为空，仍包含结尾 NUL。

**状态判读**　本次调用的结果由上列返回值表示。

<a id="hex_glove_send_command"></a>
### `hex_glove_send_command`

写入设备命令。

```c
int hex_glove_send_command(HexGloveHandle handle,int command);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `handle` | `HexGloveHandle` | 输入 | 手套句柄，由调用者持有。 |
| `command` | `int` | 输入 | 接收器命令号。0 开流，1 停流，2 关机，3 读配置，5 读 ID，6 硬件校准，8 轻量磁校准。 |

**返回值**　1 表示操作成功，0 表示操作失败。

**状态判读**　命令写入和设备回报是两个步骤；读配置、ID 或硬件信息时继续检查对应缓存的有效性。

<a id="hex_mocap_get_runtime_policy"></a>
### `hex_mocap_get_runtime_policy`

读取运行策略。

```c
int hex_mocap_get_runtime_policy(HexMocapHandle handle,int hand,HexMocapRuntimePolicy* policy);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `handle` | `HexMocapHandle` | 输入 | 动捕句柄，由调用者持有。 |
| `hand` | `int` | 输入 | 手侧，0 左手、1 右手。 |
| `policy` | `HexMocapRuntimePolicy*` | 输出 | 当前手的运行策略。调用前为带 struct_size 的结构填写 sizeof(*policy)；成功后读取。 |

**返回值**　1 表示操作成功，0 表示操作失败。调用失败时不要使用本次输出。

**状态判读**　本次调用的结果由上列返回值表示。

<a id="hex_mocap_set_runtime_policy"></a>
### `hex_mocap_set_runtime_policy`

写入运行策略。

```c
int hex_mocap_set_runtime_policy(HexMocapHandle handle,int hand,const HexMocapRuntimePolicy* policy);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `handle` | `HexMocapHandle` | 输入 | 动捕句柄，由调用者持有。 |
| `hand` | `int` | 输入 | 手侧，0 左手、1 右手。 |
| `policy` | `const HexMocapRuntimePolicy*` | 输入 | 当前手的运行策略。传入已初始化、与本版布局一致的数据。 |

**返回值**　1 表示操作成功，0 表示操作失败。

**状态判读**　设置结果由本次返回值表示，可调用 `hex_mocap_get_runtime_policy` 读回生效配置。

<a id="m-hex_self_collision_api"></a>
## 防穿模

[声明头文件](library/include/hex_glove/hex_self_collision_api.h)

[hex_mocap_get_self_collision_config](#hex_mocap_get_self_collision_config) · [hex_mocap_set_self_collision_config](#hex_mocap_set_self_collision_config)

<a id="hex_mocap_get_self_collision_config"></a>
### `hex_mocap_get_self_collision_config`

读取自碰撞配置。

```c
int hex_mocap_get_self_collision_config(HexMocapHandle handle,int hand,HexMocapSelfCollisionConfig* config);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `handle` | `HexMocapHandle` | 输入 | 动捕句柄，由调用者持有。 |
| `hand` | `int` | 输入 | 手侧，0 左手、1 右手。 |
| `config` | `HexMocapSelfCollisionConfig*` | 输出 | 当前手的防穿模参数。调用前为带 struct_size 的结构填写 sizeof(*config)；成功后读取。 |

**返回值**　1 表示操作成功，0 表示操作失败。调用失败时不要使用本次输出。

**状态判读**　本次调用的结果由上列返回值表示。

<a id="hex_mocap_set_self_collision_config"></a>
### `hex_mocap_set_self_collision_config`

写入自碰撞配置。

```c
int hex_mocap_set_self_collision_config(HexMocapHandle handle,int hand,const HexMocapSelfCollisionConfig* config);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `handle` | `HexMocapHandle` | 输入 | 动捕句柄，由调用者持有。 |
| `hand` | `int` | 输入 | 手侧，0 左手、1 右手。 |
| `config` | `const HexMocapSelfCollisionConfig*` | 输入 | 当前手的防穿模参数。传入已初始化、与本版布局一致的数据。 |

**返回值**　1 表示操作成功，0 表示操作失败。

**状态判读**　设置结果由本次返回值表示，可调用 `hex_mocap_get_self_collision_config` 读回生效配置。

<a id="m-mocap_output_sync"></a>
## 输出时间同步

[声明头文件](library/include/hex_glove/mocap_output_sync.h)

[hex_mocap_get_output_sync_config](#hex_mocap_get_output_sync_config) · [hex_mocap_get_output_sync_frame](#hex_mocap_get_output_sync_frame) · [hex_mocap_output_sync_config_init](#hex_mocap_output_sync_config_init) · [hex_mocap_set_output_sync_config](#hex_mocap_set_output_sync_config)

<a id="hex_mocap_get_output_sync_config"></a>
### `hex_mocap_get_output_sync_config`

读取双手同步参数。

```c
int hex_mocap_get_output_sync_config(HexMocapHandle handle, HexMocapOutputSyncConfig* config);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `handle` | `HexMocapHandle` | 输入 | 动捕句柄，由调用者持有。 |
| `config` | `HexMocapOutputSyncConfig*` | 输出 | 同步输出频率、延迟及间隔配置。调用前为带 struct_size 的结构填写 sizeof(*config)；成功后读取。 |

**返回值**　1 表示操作成功，0 表示操作失败。调用失败时不要使用本次输出。

**状态判读**　本次调用的结果由上列返回值表示。

<a id="hex_mocap_get_output_sync_frame"></a>
### `hex_mocap_get_output_sync_frame`

查看最新同步姿态，不弹出队列。

```c
int hex_mocap_get_output_sync_frame(HexMocapHandle handle, HexMocapOutputSyncFrame* frame);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `handle` | `HexMocapHandle` | 输入 | 动捕句柄，由调用者持有。 |
| `frame` | `HexMocapOutputSyncFrame*` | 输出 | 同步输出的时间戳、双手姿态、valid_hand_mask 和各手 invalid_reason。调用前为带 struct_size 的结构填写 sizeof(*frame)；成功后读取。 |

**返回值**　1 已复制同步帧，可能有手无效；0 参数无效或尚无可读取的已发布帧。

**状态判读**　逐手检查 valid_hand_mask；相应位为 0 时查 invalid_reason[hand]。[同步帧原因](SDK_STATUS.zh-CN.md#HexMocapOutputSyncInvalidReason)。

<a id="hex_mocap_output_sync_config_init"></a>
### `hex_mocap_output_sync_config_init`

初始化双手输出同步参数。

```c
int hex_mocap_output_sync_config_init(HexMocapOutputSyncConfig* config);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `config` | `HexMocapOutputSyncConfig*` | 输出 | 同步输出频率、延迟及间隔配置。调用前为带 struct_size 的结构填写 sizeof(*config)；成功后读取。 |

**返回值**　1 表示操作成功，0 表示操作失败。

**状态判读**　本次调用的结果由上列返回值表示。

<a id="hex_mocap_set_output_sync_config"></a>
### `hex_mocap_set_output_sync_config`

配置双手输出同步。

```c
int hex_mocap_set_output_sync_config(HexMocapHandle handle, const HexMocapOutputSyncConfig* config);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `handle` | `HexMocapHandle` | 输入 | 动捕句柄，由调用者持有。 |
| `config` | `const HexMocapOutputSyncConfig*` | 输入 | 同步输出频率、延迟及间隔配置。传入已初始化、与本版布局一致的数据。 |

**返回值**　1 表示操作成功，0 表示操作失败。

**状态判读**　设置结果由本次返回值表示，可调用 `hex_mocap_get_output_sync_config` 读回生效配置。
