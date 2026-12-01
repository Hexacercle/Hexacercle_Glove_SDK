# Android 原生库和 USB 接入

Android 库使用 NDK 构建，最低 API 为 29（Android 10）。开发时选择和应用进程匹配的 ABI。例如 ARM64 真机使用 `arm64-v8a`。由 Gradle 直接打包的预编译库放入 `app/src/main/jniLibs/<ABI>/libHexaCercleGlove.so`。各 ABI 文件名相同，请按目录区分。

```text
app/src/main/jniLibs/
  arm64-v8a/libHexaCercleGlove.so
  armeabi-v7a/libHexaCercleGlove.so
  x86_64/libHexaCercleGlove.so
  x86/libHexaCercleGlove.so
```

Gradle 工程将 `minSdk` 设为至少 `29`，用 `abiFilters` 选择需要交付的 ABI。如果应用通过 Gradle `externalNativeBuild` 构建 JNI 桥接，可直接在 CMake 中用 `add_library(HexaCercleGlove SHARED IMPORTED)` 引入发行目录里的 `.so`，以 `${ANDROID_ABI}` 选择 `IMPORTED_LOCATION`，并用 `target_link_libraries` 链接。此时由 Android Gradle 插件收集已导入的目标，避免在 `jniLibs` 重复放入同一文件。头文件搜索根为 `library/include`。SDK 的 C++ 运行时已静态链接。[Android 预编译库接入说明](https://developer.android.com/studio/projects/gradle-external-native-builds#include-prebuilt-native-libraries)

## 连接 USB 接收器

1. Android 应用通过 USB Host 枚举设备并获取用户授权。由 USB 串口驱动打开设备并配置为 921600 波特。
2. JNI 创建 `HexGloveHandle`。将 `HexGloveExternalIo` 的 `struct_size` 设为 `sizeof(HexGloveExternalIo)`，填写 `context` 和 `read`、`write`、`flush_input`，调用 `hex_glove_start_external` 接入已经打开的 USB 串口。应用按顺序执行启动、停止和销毁。
3. `read` 无数据返回 `0`，出错返回 `-1`，有数据返回实际字节数并遵守 `capacity`。`write` 全部写完返回 `1`，`flush_input` 成功返回 `1`。SDK 可能在接收线程调用这些回调。回调应及时返回，并避免通过同一 SDK 句柄重入。
4. 完成后先调用 `hex_glove_abort` 并等待返回，再释放回调上下文和关闭 USB 设备。回调上下文和设备由应用管理。手套解算与双手快照的调用顺序见 [C++ 接入](EXTERNAL_INTEGRATION.zh-CN.md)。

Android USB Host、串口驱动及 Java/Kotlin 到 JNI 的桥接由应用提供。构建 APK/AAB 时，还需通过打包工具验证原生库的 16 KB 对齐。[Android USB Host](https://developer.android.com/develop/connectivity/usb/host) · [Android 16 KB 页面支持](https://developer.android.com/guide/practices/page-sizes)

## 双有线 USB

应用分别授权并打开左右两个 USB 串口，为每个端口建立独立的 `HexGloveExternalIo` 和回调上下文，然后调用 `hex_glove_start_wired_external(glove, &left_io, &right_io)`。两组回调可由不同的接收线程同时调用。JNI 回调访问 Java/Kotlin 对象时，使用当前线程的 `JNIEnv*`，并保持所需引用的生命周期。启动失败后用 `hex_glove_get_last_wired_open_error` 查失败侧。启动成功后通过 `hex_glove_get_wired_open_mask` 监控两路连接，按手读取快照。结束时一次 `hex_glove_abort` 即可结束两路回调，再分别释放端口资源。具有系统权限和可见 tty 节点的应用也可用 `hex_glove_start_wired`。
