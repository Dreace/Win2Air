# 使用 Sender 库

公共接口见 [sender.h](../include/sender.h)。启用 `AIRPLAY2_BUILD_PROTOCOL`，将发送器加入 CMake 工程并链接 `airplay2_sender_core`。

```cmake
set(BUILD_TESTING OFF CACHE BOOL "" FORCE)
add_subdirectory("实际源码目录/airplay2-sender-core" sender)
add_executable(my_sender main.c)
target_link_libraries(my_sender PRIVATE airplay2_sender_core)
```

[构建与测试](build.md) | [上游来源](upstream.md)

## 连接

进程内只允许一个活动会话。创建时提供稳定且非零的 `sender_id`、非空的 `client_name` 和 `user_agent`、音频容量、状态回调及上下文。回调参数仅在回调期间有效。

调用者负责发现设备。填写 `sender_target` 时提供单播 IP、非零 RTSP 端口、冒号分隔的 MAC 格式标识、名称、设备广播的 features 和 0 到 100 的音量。IPv6 链路本地地址需要接口 scope，IPv4 的 scope 为零。接收器需支持音频、CoreUtils 配对与加密、PTP。

保存 `sender_connect()` 返回的 generation，在同一执行上下文持续调用 `sender_poll()`。通过 `on_state` 或 `sender_get_state()` 确认状态为 `SENDER_READY` 或 `SENDER_STREAMING` 后再提交音频。后续操作使用当前 generation。

## 音频与延迟

按采样时长提交 44100 Hz、16 位有符号小端、交错立体声 PCM。每帧 4 字节。库将 PCM 编码为 ALAC，重采样由调用者完成。`audio_capacity_bytes` 范围为 1408 字节到 64 MiB，容量和输入长度都要按帧对齐。

`sender_submit()` 返回 `SENDER_OK` 时已复制全部输入，其他结果均未接收数据。遇到 `SENDER_BACKPRESSURE` 时继续轮询，等队列腾出空间再重试同一段输入。单次输入不能超过队列容量。

用 `sender_create_ex()` 的 `initial_presentation` 设置基本延迟和设备偏移。基本延迟和叠加偏移后的值都须在 `SENDER_MIN_PRESENTATION_MS` 与 `SENDER_MAX_PRESENTATION_MS` 之间。`buffers` 控制启动预填、渲染、安全余量和重传历史，前三项之和不能超过有效延迟。

读取 `sender_get_timing()` 时，先检查 `receiver_render_available` 再使用 `receiver_render_ms`。重连会清除旧值。提交音频前可用 `sender_retarget_presentation()` 调整目标。播放期间用 `sender_set_presentation()` 清流并更新锚点，等待成功回执。

## 配对凭据

普通配对首次连接需要密码。在 `on_credentials` 返回前复制配对材料，按接收器和发送器身份安全保存。重连时提供相同的发送器身份及对应的 `sender_credentials`。瞬态配对仅对当前会话有效。

库在会话结束时清除内部副本。调用者负责保存、替换和删除凭据，认证失败时自行决定是否重试。不要将凭据写入日志、配置示例或测试报告。

## 清空和结束会话

`sender_flush()` 清空队列和重传历史，等状态恢复后再提交音频。已发送的包仍可能到达接收端。

`sender_end()` 排队结束会话，清理期间可重复调用，清理完成后返回 `SENDER_ALREADY_ENDED`。回调中可提交音频、清空或结束会话，不能递归轮询。等待终态回调和当前轮询返回后，再重连或调用 `sender_destroy()`。

记录同步返回值和异步 `sender_error` 的 `operation`、`stage`、`generation`、`platform_code`、`peer_code` 和脱敏后的 `message`。清理成功时保留之前的错误。
