# 125 项公开 C 接口 · 参数、返回值与调用状态

参数方向以调用方为参照。结构含 struct_size 时，先清零、再写入该类型实际字节数。对使用 version 的输入，优先使用该类型的初始化函数，或按头文件要求填写。以下返回值沿用原生 ABI。状态数字及位掩码见[业务状态字典](SDK_STATUS.zh-CN.md)。

## 按功能查找

- [关节角度 · 4 项](#m-hex_angles_api)
- [动画导入、播放与导出 · 15 项](#m-hex_animation_api)
- [关节联动 · 3 项](#m-hex_articulation_api)
- [校准策略 · 2 项](#m-hex_calibration_policy_api)
- [接收器与硬件校准 · 3 项](#m-hex_device_workflow_api)
- [原始手套与设备 · 7 项](#m-hex_glove_api)
- [动捕、模型与校准 · 42 项](#m-hex_mocap_api)
- [连接、事件与流控制 · 11 项](#m-hex_partner_api)
- [解算流程与角度读数 · 11 项](#m-hex_pipeline_api)
- [录制、回放与广播 · 21 项](#m-hex_recording_api)
- [设备命令与运行策略 · 6 项](#m-hex_runtime_api)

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

读取左右手的布局、产品码、开流情况和硬件报告快照。

```c
int hex_glove_get_device_snapshot(HexGloveHandle handle, HexGloveDeviceSnapshot* out);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `handle` | `HexGloveHandle` | 输入 | 手套句柄，由调用者持有。 |
| `out` | `HexGloveDeviceSnapshot*` | 输出 | 成功后读取 `product_left` 和 `product_right`。参见[产品枚举](SDK_STATUS.zh-CN.md#HexGloveProductLine)。 |

**返回值**　1 已复制快照，未连接时也能读取。0 表示句柄或输出指针无效。

**状态判读**　`product_left` 和 `product_right` 取[产品枚举](SDK_STATUS.zh-CN.md#HexGloveProductLine)，0 表示未知。旧设备缺少型号字节时可能仍按布局显示普通款。请另查[对应手的型号报告](#hex_glove_get_hardware_info)。

<a id="hex_glove_get_raw_hand_frame"></a>
### `hex_glove_get_raw_hand_frame`

读取单手传感器原始帧。21 节点骨架请用 [hex_mocap_get_display_pose](#hex_mocap_get_display_pose)。

```c
int hex_glove_get_raw_hand_frame(HexGloveHandle handle, int hand, HexGloveRawHandFrame* out_frame);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `handle` | `HexGloveHandle` | 输入 | 手套句柄，由调用者持有。 |
| `hand` | `int` | 输入 | 手侧，0 左手、1 右手。 |
| `out_frame` | `HexGloveRawHandFrame*` | 输出 | 指定手原始传感器帧。调用前为带 struct_size 的结构填写 sizeof(*out_frame)；成功后读取。 |

**返回值**　1 已复制快照，两路均无实时输入时也可返回 1。0 表示句柄、手侧、指针或结构大小无效。

**状态判读**　`root_live` 和 `tip_live` 表示对应通道在最近 2000 毫秒内收到过旋转数据。分别比较两路接收时间戳和序号。02/34 旋转帧的序号为各路接收计数的低 8 位。[序号与新帧](SDK_STATUS.zh-CN.md#input-freshness)。

<a id="hex_glove_get_receive_diagnostics"></a>
### `hex_glove_get_receive_diagnostics`

读取接收统计快照。在同一会话比较两次计数的增量。

```c
int hex_glove_get_receive_diagnostics(HexGloveHandle handle, HexGloveReceiveDiagnostics* out);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `handle` | `HexGloveHandle` | 输入 | 手套句柄，由调用者持有。 |
| `out` | `HexGloveReceiveDiagnostics*` | 输出 | 接收统计和时间诊断快照。调用前为带 struct_size 的结构填写 sizeof(*out)；成功后读取。 |

**返回值**　1 已复制统计，即使尚未收包。0 表示句柄、指针或结构大小无效。

**状态判读**　`bytes` 为接收字节数，`frames` 包括握手等协议帧。`rotations[0..3]` 依次对应左指根、左指尖、右指根、右指尖。参见[接收计数排障](DEBUGGING.zh-CN.md#frame-debug)。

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

取消当前 R 采集并保留上次已提交的零位。已完成的采集不会回退。

```c
int hex_mocap_cancel_r(HexMocapHandle handle);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `handle` | `HexMocapHandle` | 输入 | 动捕句柄，由调用者持有。 |

**返回值**　1 已处理。采集中取消会进入状态 4。0 句柄无效。

**状态判读**　[平掌 R 调用示例](README.zh-CN.md#flat-r) · [状态与进度](SDK_STATUS.zh-CN.md#HexMocapRCaptureState) · [诊断原因](SDK_STATUS.zh-CN.md#HexMocapRDiagnosticReason) · [排查步骤](DEBUGGING.zh-CN.md#r-debug)

<a id="hex_mocap_contact_recapture"></a>
### `hex_mocap_contact_recapture`

端点标定暂停在当前手指时，重新采集指定手的该手指。

```c
int hex_mocap_contact_recapture(HexMocapHandle handle, int hand_mask);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `handle` | `HexMocapHandle` | 输入 | 动捕句柄，由调用者持有。 |
| `hand_mask` | `int` | 输入 | 参与操作的手，1 左、2 右、3 双手。 |

**返回值**　1 已重启当前手指采集。0 表示句柄无效、请求或当前输入不满足条件，未执行重采。

**状态判读**　要求整轮 `state=4`、`step=4..7`。`hand_mask` 只能选本轮参与的手，选中手须有可用输入。保留其他手指和未选手。成功后继续轮询[流程状态](SDK_STATUS.zh-CN.md#seven)。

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

读取单手当前接触阶段和端点采样统计。

```c
int hex_mocap_get_contact_endpoint_status(HexMocapHandle handle, int hand, HexMocapContactEndpointStatus* status);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `handle` | `HexMocapHandle` | 输入 | 动捕句柄，由调用者持有。 |
| `hand` | `int` | 输入 | 手侧，0 左手、1 右手。 |
| `status` | `HexMocapContactEndpointStatus*` | 输出 | 端点采集阶段、已完成端点和待满足条件。调用前为带 struct_size 的结构填写 sizeof(*status)；成功后读取。 |

**返回值**　1 已复制状态，前三个基础阶段也可返回 1 且 phase 为 0。0 表示句柄、手侧、指针、结构大小无效或该手不处于支持的端点模式。

**状态判读**　`finger` 的 0 至 3 为食指至小指。按 [phase](SDK_STATUS.zh-CN.md#HexMocapContactEndpointPhase) 指示姿势。`pending_mask & 16384u` 非零时等待另一手。`completed_mask` 只描述当前手指。[整体进度](README.zh-CN.md#q17)。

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

读取每手 21 节点骨架，包括局部与世界坐标系中的位置和四元数。

```c
int hex_mocap_get_display_pose(HexMocapHandle handle, int hand, HexMocapDisplayPose* pose);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `handle` | `HexMocapHandle` | 输入 | 动捕句柄，由调用者持有。 |
| `hand` | `int` | 输入 | 手侧，0 左手、1 右手。 |
| `pose` | `HexMocapDisplayPose*` | 输出 | 21 节点局部与世界姿态，读取前检查 valid_mask / tracked_mask。调用前为带 struct_size 的结构填写 sizeof(*pose)；成功后读取。 |

**返回值**　1 已取得姿态，可包含缓存或静止姿态。0 表示句柄、手侧、输出指针或结构大小无效，或模型不可用、求解失败。

**状态判读**　先核对 `fresh_hand_mask`，再检查 `valid_mask`、`tracked_mask` 和 `frame_sequence`。参见 [新帧与跟踪掩码](SDK_STATUS.zh-CN.md#input-freshness)。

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

读取供实时渲染使用的显示姿态。

```c
int hex_mocap_get_live_render_pose(HexMocapHandle handle, int hand, HexMocapDisplayPose* pose);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `handle` | `HexMocapHandle` | 输入 | 动捕句柄，由调用者持有。 |
| `hand` | `int` | 输入 | 手侧，0 左手、1 右手。 |
| `pose` | `HexMocapDisplayPose*` | 输出 | 21 节点局部与世界姿态，读取前检查 valid_mask / tracked_mask。调用前为带 struct_size 的结构填写 sizeof(*pose)；成功后读取。 |

**返回值**　1 已取得姿态，可包含缓存或静止姿态。0 表示句柄、手侧、输出指针或结构大小无效，或模型不可用、求解失败。

**状态判读**　满足实时跟踪条件时可能对拇指姿态做插值，其他情况下可与显示姿态一致。按 [新帧与跟踪掩码](SDK_STATUS.zh-CN.md#input-freshness) 筛选有效节点。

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

在受保护 R 成功后，读取实际改变手指局部安装参考的手。仅对齐手掌或将角度读数归零时可返回 0。

```c
int hex_mocap_get_profile_r_changed_mask(HexMocapHandle handle);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `handle` | `HexMocapHandle` | 输入 | 动捕句柄，由调用者持有。 |

**返回值**　1 左、2 右、3 双手。0 表示无变化、本轮未完成或句柄为空。先确认 `state=2`。

**状态判读**　返回值本身是手掩码。[手掩码](SDK_STATUS.zh-CN.md#HexMocapHandMask)。

<a id="hex_mocap_get_profile_zero_mask"></a>
### `hex_mocap_get_profile_zero_mask`

读取已完成手势校准或导入手势档案的手。单独采集平掌 R 不会创建完整手势档案。

```c
int hex_mocap_get_profile_zero_mask(HexMocapHandle handle);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `handle` | `HexMocapHandle` | 输入 | 动捕句柄，由调用者持有。 |

**返回值**　1 左、2 右、3 双手。0 表示没有档案零位或句柄为空。

**状态判读**　返回值本身是手掩码。[手掩码](SDK_STATUS.zh-CN.md#HexMocapHandMask)。

<a id="hex_mocap_get_r_capture_diagnostic"></a>
### `hex_mocap_get_r_capture_diagnostic`

启动被拒或本轮失败后，在重试前读取诊断。`stage` 是所处环节，`reason` 是原因，`failed_hand` 为 -1、0、1 时分别代表未指定、左手、右手。

```c
int hex_mocap_get_r_capture_diagnostic(HexMocapHandle handle, HexMocapRCaptureDiagnostic* diagnostic);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `handle` | `HexMocapHandle` | 输入 | 动捕句柄，由调用者持有。 |
| `diagnostic` | `HexMocapRCaptureDiagnostic*` | 输出 | R 校准的 stage、reason、失败手和样本证据。调用前为带 struct_size 的结构填写 sizeof(*diagnostic)；成功后读取。调用前另设 version=1。 |

**返回值**　1 读到诊断。0 句柄、输出指针、结构大小或版本无效。传入 `version=1`。

**状态判读**　[平掌 R 调用示例](README.zh-CN.md#flat-r) · [状态与进度](SDK_STATUS.zh-CN.md#HexMocapRCaptureState) · [诊断原因](SDK_STATUS.zh-CN.md#HexMocapRDiagnosticReason) · [排查步骤](DEBUGGING.zh-CN.md#r-debug)

<a id="hex_mocap_get_r_capture_info"></a>
### `hex_mocap_get_r_capture_info`

读取本轮手掩码、状态和进度。持续调用 `hex_partner_tick` 推进采样。`fresh_hand_mask` 只说明本轮哪些手提供过样本。

```c
int hex_mocap_get_r_capture_info(HexMocapHandle handle, HexMocapRCaptureInfo* info);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `handle` | `HexMocapHandle` | 输入 | 动捕句柄，由调用者持有。 |
| `info` | `HexMocapRCaptureInfo*` | 输出 | R 采集的状态、手掩码和 0–1 进度。调用前为带 struct_size 的结构填写 sizeof(*info)；成功后读取。 |

**返回值**　1 读取成功，0 句柄、指针或结构大小无效。仅 `state=2` 表示采集已提交。

**状态判读**　[平掌 R 调用示例](README.zh-CN.md#flat-r) · [状态与进度](SDK_STATUS.zh-CN.md#HexMocapRCaptureState) · [诊断原因](SDK_STATUS.zh-CN.md#HexMocapRDiagnosticReason) · [排查步骤](DEBUGGING.zh-CN.md#r-debug)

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

从内存导入完整档案或有效板端包的二进制内容。

```c
int hex_mocap_profile_import(HexMocapHandle handle, const void* buffer, uint32_t size);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `handle` | `HexMocapHandle` | 输入 | 动捕句柄，由调用者持有。 |
| `buffer` | `const void*` | 输入 | 含完整档案的只读二进制缓冲区，长度由 size 指定。 |
| `size` | `uint32_t` | 输入 | 档案缓冲区实际字节数。 |

**返回值**　1 导入成功。0 表示句柄、缓冲区、长度、档案内容或当前状态等不满足要求。

**状态判读**　传入文件实际字节数。旧版有效板端包可大于新包写入上限。导入后查 [hex_mocap_get_profile_zero_mask](#hex_mocap_get_profile_zero_mask)。点表 JSON 仅供读取，不能用于导入。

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

将完整档案和同名板端包分别写入新文件。

```c
int hex_mocap_profile_save(HexMocapHandle handle, const char* path_utf8);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `handle` | `HexMocapHandle` | 输入 | 动捕句柄，由调用者持有。 |
| `path_utf8` | `const char*` | 输入 | 目标文件路径，UTF-8 且以 NUL 结尾。 |

**返回值**　1 两份文件均已写入。0 表示参数无效、采集尚未结束、文件已存在、编码或写入失败。此时仍可能已生成完整档案。

**状态判读**　例如传入 `test.hexprofile`，另一份文件为 `test.board.hxb`。使用新的 UTF-8 路径，禁止直接指定 .hxb。新板端包最大 29,999 字节，含包头。板端编码失败时先核对完整档案，重试请另取文件名。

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

开关旧版实时恢复策略，默认关闭。

```c
int hex_mocap_set_legacy_live_recovery(HexMocapHandle handle, int enabled);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `handle` | `HexMocapHandle` | 输入 | 动捕句柄，由调用者持有。 |
| `enabled` | `int` | 输入 | 开关，0 关闭、1 开启。 |

**返回值**　1 设置成功。0 表示句柄无效或 enabled 不为 0、1。

**状态判读**　切换策略会重置恢复历史。继续更新会话，等待目标手的新帧再比较姿态。

<a id="hex_mocap_set_opposition_assist_enabled"></a>
### `hex_mocap_set_opposition_assist_enabled`

开关双手的拇指对掌辅助，默认开启。

```c
int hex_mocap_set_opposition_assist_enabled(HexMocapHandle handle, int enabled);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `handle` | `HexMocapHandle` | 输入 | 动捕句柄，由调用者持有。 |
| `enabled` | `int` | 输入 | 开关，0 关闭、1 开启。 |

**返回值**　1 设置成功。0 表示句柄无效或 enabled 不为 0、1。

**状态判读**　用后续新帧检查显示姿态。此设置本身不会执行标定或建立新零位。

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

按实际布局启动[六动作端点标定](README.zh-CN.md#q17)。

```c
int hex_mocap_seven_step_begin_endpoints(HexMocapHandle handle, int hand_mask);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `handle` | `HexMocapHandle` | 输入 | 动捕句柄，由调用者持有。 |
| `hand_mask` | `int` | 输入 | 参与操作的手，1 左、2 右、3 双手。 |

**返回值**　1 已启动。0 表示句柄、掩码、布局、骨架映射、输入或当前标定状态等不满足条件。

**状态判读**　继续调用 `hex_partner_tick` 和 [hex_mocap_seven_step_get_state](#hex_mocap_seven_step_get_state)。阶段 1 和 2 都保持自然平掌。仅在整轮 `state=2` 时使用完成结果。

<a id="hex_mocap_seven_step_cancel"></a>
### `hex_mocap_seven_step_cancel`

取消正在进行或失败的标定，恢复本轮开始前的档案。

```c
int hex_mocap_seven_step_cancel(HexMocapHandle handle);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `handle` | `HexMocapHandle` | 输入 | 动捕句柄，由调用者持有。 |

**返回值**　1 已取消。0 表示句柄无效、状态不允许取消或恢复档案失败。

**状态判读**　只能在 `state=1` 或 `state=4` 时取消。成功后[整轮状态](SDK_STATUS.zh-CN.md#seven)为 3。

<a id="hex_mocap_seven_step_get_state"></a>
### `hex_mocap_seven_step_get_state`

读取整轮端点标定的状态、阶段、进度和待满足条件。

```c
int hex_mocap_seven_step_get_state(HexMocapHandle handle, HexMocapSevenStepState* state);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `handle` | `HexMocapHandle` | 输入 | 动捕句柄，由调用者持有。 |
| `state` | `HexMocapSevenStepState*` | 输出 | 当前步骤、完成步骤及待满足条件。调用前为带 struct_size 的结构填写 sizeof(*state)；成功后读取。 |

**返回值**　1 已复制状态，空闲或标定失败时也可返回 1。0 表示句柄、指针或结构大小无效。

**状态判读**　`state` 为 0 空闲、1 进行中、2 完成、3 已取消、4 失败。`step` 是七个阶段之一。按[状态与位掩码](SDK_STATUS.zh-CN.md#seven)解释 `completed_steps` 和 `pending_mask`。[失败排查](DEBUGGING.zh-CN.md#endpoint-debug)。

<a id="hex_mocap_start_guarded_profile_r"></a>
### `hex_mocap_start_guarded_profile_r`

按手势档案校验平掌，保留拇指安装参考。至少一只目标手需有档案零位，否则拒绝启动并报告原因 13。双手请求中无档案的一侧按普通平掌采集。

```c
int hex_mocap_start_guarded_profile_r(HexMocapHandle handle,int hand_mask,float seconds);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `handle` | `HexMocapHandle` | 输入 | 动捕句柄，由调用者持有。 |
| `hand_mask` | `int` | 输入 | 参与操作的手，1 左、2 右、3 双手。 |
| `seconds` | `float` | 输入 | R 参考采集时长，单位秒。允许 0.5–10 秒。 |

**返回值**　1 已受理，0 拒绝。已有采集时重复启动会保留原请求。所有选中手同时提交，结果查 `state`。

**状态判读**　[平掌 R 调用示例](README.zh-CN.md#flat-r) · [状态与进度](SDK_STATUS.zh-CN.md#HexMocapRCaptureState) · [诊断原因](SDK_STATUS.zh-CN.md#HexMocapRDiagnosticReason) · [排查步骤](DEBUGGING.zh-CN.md#r-debug)

<a id="hex_mocap_start_r_capture_remount"></a>
### `hex_mocap_start_r_capture_remount`

重新佩戴后按当前平掌重建安装零位，保留个人动作范围。需要重建拇指安装参考时也可使用。时长达到 0.5 秒时筛选稳定样本。

```c
int hex_mocap_start_r_capture_remount(HexMocapHandle handle, int hand_mask, float seconds);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `handle` | `HexMocapHandle` | 输入 | 动捕句柄，由调用者持有。 |
| `hand_mask` | `int` | 输入 | 参与操作的手，1 左、2 右、3 双手。 |
| `seconds` | `float` | 输入 | R 参考采集时长，单位秒。允许 0.05–10 秒。 |

**返回值**　1 已受理，0 拒绝。持续更新并读取 `hex_mocap_get_r_capture_info`，等待 `state=2`。

**状态判读**　[平掌 R 调用示例](README.zh-CN.md#flat-r) · [状态与进度](SDK_STATUS.zh-CN.md#HexMocapRCaptureState) · [诊断原因](SDK_STATUS.zh-CN.md#HexMocapRDiagnosticReason) · [排查步骤](DEBUGGING.zh-CN.md#r-debug)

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

在更新会话后读取连接、操作和错误状态。

```c
int hex_partner_get_status(HexPartnerHandle handle, HexPartnerStatus* output);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `handle` | `HexPartnerHandle` | 输入 | 连接控制器句柄，由调用者持有。 |
| `output` | `HexPartnerStatus*` | 输出 | 连接阶段、手掩码、最近操作及错误。调用前为带 struct_size 的结构填写 sizeof(*output)；成功后读取。 |

**返回值**　1 已复制状态，离线也可读取。0 表示句柄、指针或结构大小无效。

**状态判读**　连接看 [phase](SDK_STATUS.zh-CN.md#HexPartnerPhase)，操作看 [operation_state](SDK_STATUS.zh-CN.md#HexPartnerOperationState)，失败查 [operation_error 或 last_error](SDK_STATUS.zh-CN.md#HexPartnerError)。本次有无新帧看 [新帧与跟踪掩码](SDK_STATUS.zh-CN.md#input-freshness)。

<a id="hex_partner_get_timing"></a>
### `hex_partner_get_timing`

读取主机端的新帧频率、数据年龄与双手到达时间差。

```c
int hex_partner_get_timing(HexPartnerHandle handle, HexPartnerTiming* output);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `handle` | `HexPartnerHandle` | 输入 | 连接控制器句柄，由调用者持有。 |
| `output` | `HexPartnerTiming*` | 输出 | 连接与每手数据的时间统计。调用前为带 struct_size 的结构填写 sizeof(*output)；成功后读取。 |

**返回值**　1 已复制统计，尚无帧也可读取。0 表示句柄、指针或结构大小无效。

**状态判读**　`last_fresh_age_ms[hand]` 为 -1 时该手尚无记录。`hand_arrival_gap_ms` 为 -1 时仍缺至少一侧记录。`observed_hz` 是主机端估计值。参见 [新帧与跟踪掩码](SDK_STATUS.zh-CN.md#input-freshness)。

<a id="hex_partner_stream_control"></a>
### `hex_partner_stream_control`

请求开始或停止数据流。传入 start=1 开流，对应原始命令 0。传入 start=0 停流，对应原始命令 1。

```c
int hex_partner_stream_control(HexPartnerHandle handle, int start);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `handle` | `HexPartnerHandle` | 输入 | 连接控制器句柄，由调用者持有。 |
| `start` | `int` | 输入 | 0 请求停止流、1 请求开始流。 |

**返回值**　1 已写入流控制命令。0 表示句柄或参数无效、端口未打开、当前操作不允许切换，或写入失败。

**状态判读**　成功切换会重置新帧和流状态统计。继续更新会话并检查[连接阶段](SDK_STATUS.zh-CN.md#HexPartnerPhase)。开流后等目标手有新帧，停流后检查 STREAM_PAUSED。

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

读取无线接收器缓存的六位 ID，保留前导零。参见[多设备标识示例](README.zh-CN.md#receiver-id)。

```c
int hex_glove_get_device_id(HexGloveHandle handle,char* output,uint32_t capacity);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `handle` | `HexGloveHandle` | 输入 | 手套句柄，由调用者持有。 |
| `output` | `char*` | 输出 | 6 位 ASCII 设备 ID 加末尾 NUL。 |
| `capacity` | `uint32_t` | 输入 | 设备 ID 输出缓冲区容量，至少 7 字节。 |

**返回值**　1 已写入六位数字和 NUL。0 表示无线会话未运行、暂无有效 ID、句柄或指针无效，或容量小于 7 字节。失败时输出不变。

**状态判读**　读取时不发命令。短回复和扩展回复均可提供 ID。左右手共用同一接收器 ID，单手是否有新输入请另查 [新帧与跟踪掩码](SDK_STATUS.zh-CN.md#input-freshness)。

<a id="hex_glove_get_hardware_info"></a>
### `hex_glove_get_hardware_info`

读取指定手最近一次硬件报告。参见[型号与尺码](README.zh-CN.md#glove-model)。

```c
int hex_glove_get_hardware_info(HexGloveHandle handle,int hand,HexGloveHardwareInfo* info);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `handle` | `HexGloveHandle` | 输入 | 手套句柄，由调用者持有。 |
| `hand` | `int` | 输入 | 手侧，0 左手、1 右手。 |
| `info` | `HexGloveHardwareInfo*` | 输出 | 每只手的硬件信息、有效标志和传感器数量。调用前为带 struct_size 的结构填写 sizeof(*info)；成功后读取。 |

**返回值**　1 已复制硬件信息，尚无有效报告时也可返回 1。0 表示句柄、手侧、指针或结构大小无效。

**状态判读**　`valid` 只表示版本字节有效。先用 `layout` 区分 M7 和 M11，再按 [glove_model](SDK_STATUS.zh-CN.md#HexGloveModel) 判断普通款及 Pro Q、F、S。`glove_size` 的 0 至 3 依次为 S、M、L、XL。型号和尺码各自用 -1 表示未知。用 `revision` 判断硬件报告有无更新。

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

向已打开的设备端口写入命令。双有线模式会尝试写入两个端口。

```c
int hex_glove_send_command(HexGloveHandle handle,int command);
```

| 参数 | C 类型 | 方向 | 说明 |
| --- | --- | --- | --- |
| `handle` | `HexGloveHandle` | 输入 | 手套句柄，由调用者持有。 |
| `command` | `int` | 输入 | 接收器命令号。0 开流，1 停流，2 关机，3 读配置，5 读 ID，6 硬件校准，8 轻量磁校准。 |

**返回值**　1 命令写入成功。0 表示句柄、命令或连接状态无效，或写入失败。双有线返回 0 时可能已有一侧写入成功。

**状态判读**　写入成功后仍要等待设备反馈。命令 5 保留已有 ID，立即读取可能得到旧值。[ID 排查](DEBUGGING.zh-CN.md#id-debug)。开停流时注意原始命令编号和 [start 参数](#hex_partner_stream_control)取值相反。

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
