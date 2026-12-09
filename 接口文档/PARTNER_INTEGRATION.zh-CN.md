# 自动搜索与重连

通过 HexPartnerConfig 设置端口搜索、重连和超时，创建会话后用单调毫秒时间持续调用 hex_partner_tick。连接与重试进度见 HexPartnerStatus，事件按序号读取。

[接入顺序](README.zh-CN.md) · [连接与事件示例](../examples/partner_workflow/main.cpp) · [连接状态码](SDK_STATUS.zh-CN.md#HexPartnerPhase)
