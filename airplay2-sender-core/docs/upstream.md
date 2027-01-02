# 上游来源与同步

上游版本以完整 Git commit ID 标识。许可文本保留在 `LICENSES/`，源码中的版权与许可声明继续保留。

| 仓库 | Commit ID | 用途 |
| --- | --- | --- |
| https://github.com/owntone/owntone-server | `4fa5dccfb69622f42e77bd05628034a69a567d57` | 发送协议、内置 pair_ap、内置 libairptp、RTSP/RTP |
| https://github.com/ejurgensen/pair_ap | `7f53a9c1369162d40c903e3d3df95083ef398d99` | 独立配对实现参考 |
| https://github.com/owntone/libairptp | `7e2252e0258525b3480b54b1906038fee230e981` | 独立 PTP 实现参考 |
| https://github.com/mikebrady/shairport-sync | `01078ad15d4da06dffba0c5f15ffeaf9146a2a2a` | 接收器行为参考 |
| https://github.com/mikebrady/nqptp | `c925f27c1fd12e4033ac477e5a405969b0b0260b` | 接收端时钟参考 |

Windows 静态依赖使用 libgpg-error 1.43（LGPL-2.1-or-later）、libgcrypt 1.9.4（LGPL-2.1-or-later）、libsodium 1.0.18（ISC）、libevent 2.1.12（上游 LICENSE）、libplist 2.2.0（LGPL-2.1-or-later）和 FFmpeg 4.4.2（LGPL-2.1-or-later）。各依赖保留独立许可文本。发送器包含 OwnTone 的 GPL 代码，MIT 组件的许可不能替代组合后的许可要求。

## 模块边界

| 独立模块 | 对应上游内容 | 同步时保留的边界 |
| --- | --- | --- |
| `core/session.c` | OwnTone `src/outputs/airplay.c` | RTSP 序列、配对模式、发送及重传、保活；调用者提供目标，运行时排队通知 |
| `core/pairing/` | OwnTone 内置 `src/pair_ap/` | 固定密码后端、普通与瞬态流程；调用者保存长期材料 |
| `core/rtsp.c`、`core/rtp.c` | evrtsp、rtp_common | 消息解析、加密控制、包历史及错误处理 |
| `core/codec.c`、`core/crypto/` | transcode、airplay 密码辅助 | 固定 PCM 格式及 ALAC 封包、原始密码语义 |
| `core/ptpd.c`、`ptp/` | OwnTone 内置 libairptp | 私有 daemon、同步消息及单调时基 |
| `core/runtime.c`、`include/sender.h` | 本地调用边界 | 单活动会话、generation、背压、轮询及锁外回调 |
| `platform/` | 本地系统边界 | socket、时钟、接口、随机、线程与事件；同时保留 POSIX 和 Windows |

## 同步上游时检查

- 保留配对和启动请求的顺序。配对成功后重新连接验证，配置流后再设置音量。
- 核对 `timestamp_set` 的 `pos + pending - output_buffer_samples` 和 `packets_sync_send` 的播放偏移，避免重复计算延迟。
- FLUSH 后继续递增 RTP 序号。待机期间按时钟推进时间戳，恢复时从 FLUSH 公布的时间戳开始。FLUSH 或重设播放参数失败后重建会话。
- 首个完整 RTP 包发送成功后再切换到发送状态。初次播放和 FLUSH 后恢复都要保留首包标记。
- 控制请求串行执行。音量查询和元数据更新是本地扩展，接收器拒绝元数据时应继续播放。

更新相关 [C 测试](build.md) 并记录上游 commit ID。
