# 连接、重连与校准

初始化连接会话后，用同一线程调用 `hex_partner_connect` 和 `hex_partner_tick`。轮询 `hex_partner_get_status` 获取连接状态和错误。已受理的请求需要继续推进，再读取最终状态并处理跟踪数据。

[连接顺序与事件轮询](README.zh-CN.md) · [自动连接示例](../examples/partner_workflow/main.cpp) · [连接故障定位](DEBUGGING.zh-CN.md)
