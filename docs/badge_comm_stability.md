# ESP32-S2 Badge 通信稳定性测试

- 运行标识 /badge_comm_e6373d68bb074eddbea3486808e0257d.bin
- 时区 America/Chicago，更新 2026-11-28T16:47:23-06:00
- 主机 macOS 27.2 (26B123)，Python 3.14.0，pySerial 3.5。
- CLI 子进程超时 15 s，串口探针超时 10 s，枚举等待最多 6 s，硬重启的 USB 观察窗口为 8 s。
- 目录、上传、重启及自动中断轮次先从板上读取并运行已校验的当前 main.py。一次性内存探针观察首次调用 asyncio.sleep_ms，恢复原函数，输出唯一运行标记后关闭主机端口。
- 硬重启安排在清理之后，观察 USB 重枚举并被动打开新串口，避免再次中断正常启动的应用。
- 两组 Friendly ↔ Raw 均通过 pySerial 测试字节级切换。其余协议测试通过各组 mpremote 执行，硬重启后的新端口用 pySerial 打开。
- 计时使用单调时钟。操作耗时与启动应用耗时分列，上传组包括上传、读回和逐字节校验。
- PREP_FAIL / PREP_TIMEOUT 表示未确认应用正在运行，未执行对应动作。
- 原厂 Flash 备份开始前为 4194304 B，SHA-256 2001c9db88e44d43f257969bcc4e6895ecb77a957faafca716ea083cc179229a。
- 官方 mpremote 1.29.0 wheel 的 SHA-256 dedac688bcd65b9d4d5b7a66119332f2830000088321107994959333f53e41c8。当前安装与官方 11 个 Python 文件逐字节一致。
- 真机固件、当前 main.py SHA-256 及临时路径检查 (name='micropython', version=(1, 29, 0, ''), _machine='Generic ESP32S2 module with ESP32-S2', _mpy=11014, _build='ESP32_GENERIC_S2', _thread='GIL') / 2c59d701099949734a7436a894bee3f8f7bcc06f446617119278361262defa73 / True
- 原厂 Flash 备份结束后 SHA-256 2001c9db88e44d43f257969bcc4e6895ecb77a957faafca716ea083cc179229a，大小及哈希均一致。

## 汇总

| 客户端 | 项目 | 通过 / 总计 | 成功率 | 超时 | 准备失败 | 通过耗时最小 / 中位 / 最大 (s) |
|---|---|---:|---:|---:|---:|---:|
| 官方 wheel | 目录列表 | 30 / 30 | 100.0% | 0 | 0 | 0.146 / 0.169 / 0.242 |
| 官方 wheel | 上传、读回与校验 | 30 / 30 | 100.0% | 0 | 0 | 0.459 / 0.759 / 5.488 |
| 官方 wheel | Friendly ↔ Raw | 3 / 3 | 100.0% | 0 | 0 | 0.106 / 0.108 / 0.120 |
| 官方 wheel | 软重启与重连 | 3 / 3 | 100.0% | 0 | 0 | 0.250 / 0.255 / 0.268 |
| 官方 wheel | 运行中自动中断及 Raw 握手 | 3 / 3 | 100.0% | 0 | 0 | 0.136 / 0.140 / 0.140 |
| 本机安装 | 目录列表 | 30 / 30 | 100.0% | 0 | 0 | 0.197 / 0.220 / 0.378 |
| 本机安装 | 上传、读回与校验 | 30 / 30 | 100.0% | 0 | 0 | 0.506 / 0.759 / 5.524 |
| 本机安装 | Friendly ↔ Raw | 3 / 3 | 100.0% | 0 | 0 | 0.105 / 0.106 / 0.117 |
| 本机安装 | 软重启与重连 | 3 / 3 | 100.0% | 0 | 0 | 0.231 / 0.246 / 0.248 |
| 本机安装 | 运行中自动中断及 Raw 握手 | 3 / 3 | 100.0% | 0 | 0 | 0.124 / 0.137 / 0.145 |
| 收尾 | 删除并确认临时文件 | 1 / 1 | 100.0% | 0 | 0 | 0.209 / 0.209 / 0.209 |
| 官方 wheel | 硬重启与 USB 重枚举 | 1 / 1 | 100.0% | 0 | 0 | 1.384 / 1.384 / 1.384 |

## 结论与范围

- 本轮在同一块 Badge、同一台 Mac 上完成。官方 wheel 和本机安装各跑完 30 次目录读取、30 次上传读回及校验。4 个二进制载荷尺寸为 64、257、2,048 和 8,192 字节。
- 两组的目录读取与传输均通过。最慢的一轮读写校验耗时 5.524 s，包含上传和读回。整个测试未复现早先的串口打开或 Raw REPL 超时。
- 硬重启用官方 mpremote 的 `resume + reset` 触发。0.943 s 时观察到新的 I/O Registry ID。采样未捕获单独的移除事件，因此没有估算离线时长。设备以同一序列号和 `/dev/cu.usbmodem101` 路径重新连接，整轮耗时 1.384 s。
- 当前本机 mpremote 的源码等同于官方 wheel。本轮没有历史临时补丁的实物样本可供对比，结果也无法单独归因于固件升级。当前 `main.py` 是每 50 ms 让出一次的 asyncio 循环，早先的原厂应用和 Windows 环境不在本轮矩阵内。
- 设备端专用测试文件已删除并确认不存在。原厂 4 MiB Flash 备份在测试前后的长度和 SHA-256 一致。测试只执行了临时文件上传、读回、删除以及正常软硬重启。

## 复跑

从项目根目录运行。把 USB 序列号换为 `mpremote connect list` 第二列中目标 Badge 的值。每次使用新的报告路径。

```sh
wheel_dir="$(mktemp -d)"
.venv/bin/python -m pip download --index-url https://pypi.org/simple --no-deps --only-binary=:all: \
  --dest "$wheel_dir" mpremote==1.29.0
.venv/bin/python tools/badge_comm_test.py --serial 68b6b31298de0000 \
  --wheel "$wheel_dir/mpremote-1.29.0-py3-none-any.whl" \
  --report docs/badge_comm_rerun.md
```

官方来源 [PyPI mpremote 1.29.0](https://pypi.org/project/mpremote/1.29.0/) 和 [MicroPython 1.29.0 mpremote 文档](https://docs.micropython.org/en/v1.29.0/reference/mpremote.html)。

## 逐次记录

| 客户端 | 项目 | 次数 | 结果 | 启动应用 (s) | 操作 (s) | 观察、异常或校验 |
|---|---|---:|---|---:|---:|---|
| 官方 wheel | 目录列表 | 1 | PASS | 0.275 | 0.159 | BADGE_LOOP_e2d633a4540c470b8a11549bcfe32ffd；ls : ⏎          139 boot.py ⏎          105 main.py |
| 官方 wheel | 目录列表 | 2 | PASS | 0.249 | 0.158 | BADGE_LOOP_8776710d20fb41148a836393323426c4；ls : ⏎          139 boot.py ⏎          105 main.py |
| 官方 wheel | 目录列表 | 3 | PASS | 0.252 | 0.176 | BADGE_LOOP_2567fb54e60b45adadcd752df4cdb940；ls : ⏎          139 boot.py ⏎          105 main.py |
| 官方 wheel | 目录列表 | 4 | PASS | 0.253 | 0.167 | BADGE_LOOP_c4d894bf47b64e05a1e5e6863dbc6ab5；ls : ⏎          139 boot.py ⏎          105 main.py |
| 官方 wheel | 目录列表 | 5 | PASS | 0.256 | 0.163 | BADGE_LOOP_ef313d9e171f4091989147f134113104；ls : ⏎          139 boot.py ⏎          105 main.py |
| 官方 wheel | 目录列表 | 6 | PASS | 0.248 | 0.146 | BADGE_LOOP_3d9ade41dc2143a3a1975ff2b4f1a748；ls : ⏎          139 boot.py ⏎          105 main.py |
| 官方 wheel | 目录列表 | 7 | PASS | 0.246 | 0.165 | BADGE_LOOP_961a5f4f1ad8479f88bf391375286301；ls : ⏎          139 boot.py ⏎          105 main.py |
| 官方 wheel | 目录列表 | 8 | PASS | 0.259 | 0.179 | BADGE_LOOP_87343a742795448d9aa41bbfab8026d8；ls : ⏎          139 boot.py ⏎          105 main.py |
| 官方 wheel | 目录列表 | 9 | PASS | 0.254 | 0.191 | BADGE_LOOP_3f754486794544339bf5c0c509df28db；ls : ⏎          139 boot.py ⏎          105 main.py |
| 官方 wheel | 目录列表 | 10 | PASS | 0.268 | 0.171 | BADGE_LOOP_135a639695834e228fa8d7149d2abc4c；ls : ⏎          139 boot.py ⏎          105 main.py |
| 官方 wheel | 目录列表 | 11 | PASS | 0.256 | 0.191 | BADGE_LOOP_333fff0d4b274f61a9c1603b18773326；ls : ⏎          139 boot.py ⏎          105 main.py |
| 官方 wheel | 目录列表 | 12 | PASS | 0.257 | 0.179 | BADGE_LOOP_9091d5715c964a25907a1e3cf72d93de；ls : ⏎          139 boot.py ⏎          105 main.py |
| 官方 wheel | 目录列表 | 13 | PASS | 0.257 | 0.171 | BADGE_LOOP_c0427c29afa8489b9f76b0f192ecab58；ls : ⏎          139 boot.py ⏎          105 main.py |
| 官方 wheel | 目录列表 | 14 | PASS | 0.257 | 0.177 | BADGE_LOOP_692da77c66894c24a566b6924a33b299；ls : ⏎          139 boot.py ⏎          105 main.py |
| 官方 wheel | 目录列表 | 15 | PASS | 0.277 | 0.159 | BADGE_LOOP_3b3cc9e5a5a64c95a14c88f235872dbf；ls : ⏎          139 boot.py ⏎          105 main.py |
| 官方 wheel | 目录列表 | 16 | PASS | 0.257 | 0.242 | BADGE_LOOP_f28bd828b59143bc82918669248f99b3；ls : ⏎          139 boot.py ⏎          105 main.py |
| 官方 wheel | 目录列表 | 17 | PASS | 0.248 | 0.164 | BADGE_LOOP_582d4818fb7b4b86be86f5cf5936e50f；ls : ⏎          139 boot.py ⏎          105 main.py |
| 官方 wheel | 目录列表 | 18 | PASS | 0.251 | 0.164 | BADGE_LOOP_dc40309e480c4996a4f4cafade375117；ls : ⏎          139 boot.py ⏎          105 main.py |
| 官方 wheel | 目录列表 | 19 | PASS | 0.244 | 0.174 | BADGE_LOOP_6d5331dcceaa45039f8b8df91f681123；ls : ⏎          139 boot.py ⏎          105 main.py |
| 官方 wheel | 目录列表 | 20 | PASS | 0.257 | 0.160 | BADGE_LOOP_311680f59c914e1cb6c44a5f51628478；ls : ⏎          139 boot.py ⏎          105 main.py |
| 官方 wheel | 目录列表 | 21 | PASS | 0.261 | 0.167 | BADGE_LOOP_40fff357c86e47babee56acc0fcb8f93；ls : ⏎          139 boot.py ⏎          105 main.py |
| 官方 wheel | 目录列表 | 22 | PASS | 0.253 | 0.170 | BADGE_LOOP_8951ac9e38e74249a8d0dedd367698c8；ls : ⏎          139 boot.py ⏎          105 main.py |
| 官方 wheel | 目录列表 | 23 | PASS | 0.258 | 0.175 | BADGE_LOOP_5d76c0e6d3da449e96af8791fd71249a；ls : ⏎          139 boot.py ⏎          105 main.py |
| 官方 wheel | 目录列表 | 24 | PASS | 0.253 | 0.163 | BADGE_LOOP_ebd19a3f4b994391a4ad6df8ecbf301b；ls : ⏎          139 boot.py ⏎          105 main.py |
| 官方 wheel | 目录列表 | 25 | PASS | 0.249 | 0.173 | BADGE_LOOP_5b31b625cfd140f58e381195d5bef3c8；ls : ⏎          139 boot.py ⏎          105 main.py |
| 官方 wheel | 目录列表 | 26 | PASS | 0.276 | 0.165 | BADGE_LOOP_a9d1033176af40cf90f9eb71a07b9623；ls : ⏎          139 boot.py ⏎          105 main.py |
| 官方 wheel | 目录列表 | 27 | PASS | 0.252 | 0.150 | BADGE_LOOP_a9515e781117407c87971089821da435；ls : ⏎          139 boot.py ⏎          105 main.py |
| 官方 wheel | 目录列表 | 28 | PASS | 0.247 | 0.173 | BADGE_LOOP_0dfc870b185246188216a0a546321baa；ls : ⏎          139 boot.py ⏎          105 main.py |
| 官方 wheel | 目录列表 | 29 | PASS | 0.246 | 0.167 | BADGE_LOOP_c37b699b1cd9414881bafdd50ce20f94；ls : ⏎          139 boot.py ⏎          105 main.py |
| 官方 wheel | 目录列表 | 30 | PASS | 0.248 | 0.173 | BADGE_LOOP_b716960ffbbe411ab9823c03a1f617be；ls : ⏎          139 boot.py ⏎          105 main.py |
| 官方 wheel | 上传、读回与校验 | 1 | PASS | 0.248 | 0.459 | BADGE_LOOP_42b455950714460b900499d0b4ce0dd3；64 B；SHA-256 e8d2974810e893d5fd5c031442930c892cdae582fac44e6b0987fdda30b9145f |
| 官方 wheel | 上传、读回与校验 | 2 | PASS | 0.274 | 0.667 | BADGE_LOOP_dc4973205d9e43cfa41482b6e0af4eb3；257 B；SHA-256 473fbc6086b97a68be6289c6006c52d802c6d962ec5d8e81ee2ae4a229db24c8 |
| 官方 wheel | 上传、读回与校验 | 3 | PASS | 0.269 | 1.713 | BADGE_LOOP_382199ddfd934d6380d70ae40073d3bf；2048 B；SHA-256 c77246cd99b3e7dd45530ea9a08adc995061c00dad4eb2cd7d82ec4960683b33 |
| 官方 wheel | 上传、读回与校验 | 4 | PASS | 0.262 | 5.431 | BADGE_LOOP_5950b79662094c8cada2d8d695467b4e；8192 B；SHA-256 bd24b13890b1abcb0550ac0e031e968747807134603ef28864c6e9c7b75d347b |
| 官方 wheel | 上传、读回与校验 | 5 | PASS | 0.266 | 0.506 | BADGE_LOOP_5150d39043d1409786b6904b428334e7；64 B；SHA-256 e3d5026506c9271fc5e376cc0100a1c9113c46f332b98584d20e5a1e8949bb52 |
| 官方 wheel | 上传、读回与校验 | 6 | PASS | 0.266 | 0.688 | BADGE_LOOP_62f9bf4fff99452b8cc3c71d19ed0fd4；257 B；SHA-256 1ad2a369d4e62c21fc51658e6666aacd9202b52dfa767654fd1c0af572fed907 |
| 官方 wheel | 上传、读回与校验 | 7 | PASS | 0.272 | 1.745 | BADGE_LOOP_e85ba44a0fd0466e8088df083eca472a；2048 B；SHA-256 65ce7b60cdcea4227899652db9d3247b053f2fbd1a113271e37ca79559766044 |
| 官方 wheel | 上传、读回与校验 | 8 | PASS | 0.272 | 5.289 | BADGE_LOOP_495adc4e938a40fbb3288f22d341c222；8192 B；SHA-256 c1b08f57a686b14e4176d3eaac620887a7a291b4a3240861b945888192aeba80 |
| 官方 wheel | 上传、读回与校验 | 9 | PASS | 0.263 | 0.539 | BADGE_LOOP_4bf30b278b854f238aaffb2d9f9eef25；64 B；SHA-256 68e1d597d2580f3332daa5bf9e1bac9c1c681cf11a4bf888a3f7aa2bf284d5cd |
| 官方 wheel | 上传、读回与校验 | 10 | PASS | 0.274 | 0.713 | BADGE_LOOP_51da75a25ff74707ac73a6c7bfc62d80；257 B；SHA-256 241f1f4b6bfbed77f2ebe510a007513a699cb02ba1fa2677f7e266c400695418 |
| 官方 wheel | 上传、读回与校验 | 11 | PASS | 0.285 | 1.821 | BADGE_LOOP_3efa70f45bfc44c5993f01b05ac075e8；2048 B；SHA-256 7b6609f79bb6b037e3dddbab06915fd720161b0972048dcfb4bd02c53e960ad3 |
| 官方 wheel | 上传、读回与校验 | 12 | PASS | 0.290 | 5.400 | BADGE_LOOP_a208d9c52d274e67ad60b9c91608ff59；8192 B；SHA-256 1528ea2403d5184812e8f16178484105eb04025499b81256fa98dd84679cad67 |
| 官方 wheel | 上传、读回与校验 | 13 | PASS | 0.278 | 0.556 | BADGE_LOOP_6494d685d2794b5a831de5c69c3ba7a8；64 B；SHA-256 b6367c6e60d1e5f4e690f7d502d2e191a5370d1c9f62d5ecf5dc59c380d45ce3 |
| 官方 wheel | 上传、读回与校验 | 14 | PASS | 0.269 | 0.708 | BADGE_LOOP_37f1a4a077804d7da07ef821639aa9c9；257 B；SHA-256 5e0c8beb91b2e3e2cb0236166bbec6d089af81bc512ebe7fa8f4565afdaba3ab |
| 官方 wheel | 上传、读回与校验 | 15 | PASS | 0.268 | 1.697 | BADGE_LOOP_ddab3407876b401892a7e5805586083a；2048 B；SHA-256 6d04bc2d5480f31c4d43c5793c704209095db5336100055ebff69b826cffdb63 |
| 官方 wheel | 上传、读回与校验 | 16 | PASS | 0.274 | 5.413 | BADGE_LOOP_9b5f59eeff534710898a8ea36d1c2479；8192 B；SHA-256 4bc78b5d1b76f593153d7fded54b4d494e57bedec513fcc70ba06f584c72302e |
| 官方 wheel | 上传、读回与校验 | 17 | PASS | 0.293 | 0.568 | BADGE_LOOP_47b97b42fd584c75b46d50e8da206477；64 B；SHA-256 956655b4e31f27016e2874e931a6a3441debfbf785f0b424f1ac1a9269b899b4 |
| 官方 wheel | 上传、读回与校验 | 18 | PASS | 0.278 | 0.706 | BADGE_LOOP_a728b176e1a64574930781a1c33a3c4f；257 B；SHA-256 9e27be6391e37555cb6b47f4b56f85d4bc590dd4483a77ea128cd61dcf479540 |
| 官方 wheel | 上传、读回与校验 | 19 | PASS | 0.272 | 1.814 | BADGE_LOOP_0370005d216b4fecb1fcafeee972fdbc；2048 B；SHA-256 34ea1874e41e8b0c5483291ac061f3d8daa3f3dd58eb05471a8eaccfa4205bf5 |
| 官方 wheel | 上传、读回与校验 | 20 | PASS | 0.291 | 5.487 | BADGE_LOOP_88ea843a576b4db6b599af6c22697578；8192 B；SHA-256 17cdc66130d64a1baba3fc5338a9281aec28d36f6ec77c5a1ab878622005916e |
| 官方 wheel | 上传、读回与校验 | 21 | PASS | 0.295 | 0.593 | BADGE_LOOP_bbf20599e8254b2ebd128f6a880399c1；64 B；SHA-256 c2fdd7260a43cf2a70258846b4ef6e37289e288da49f6d1df494970039cd0ce4 |
| 官方 wheel | 上传、读回与校验 | 22 | PASS | 0.286 | 0.702 | BADGE_LOOP_88347206ce224d82986e1128b6af229c；257 B；SHA-256 41eaf425d52e3185b9d486fb2b1c6b39febf3f75c20f9fecb15bba51811753f0 |
| 官方 wheel | 上传、读回与校验 | 23 | PASS | 0.284 | 1.787 | BADGE_LOOP_2d8d97f0d22e4f9e8b7eca961fdbd4df；2048 B；SHA-256 6c0aabbbabd7ce8936c811c8f6c5b14b14fdbb448374e75b538a8510c7733bc6 |
| 官方 wheel | 上传、读回与校验 | 24 | PASS | 0.296 | 5.455 | BADGE_LOOP_3c09bca1c5a142bf9f667447507a21c0；8192 B；SHA-256 2eda64952033888131433007d0e1550c468842350feac7527bfa5c157d56cbc0 |
| 官方 wheel | 上传、读回与校验 | 25 | PASS | 0.288 | 0.575 | BADGE_LOOP_5c6a39bc9db14d92b4a21823ab8b913d；64 B；SHA-256 7fcad573fd4cae2569b47185a9589e941d76d12be091318f2f08ff72cced9c1c |
| 官方 wheel | 上传、读回与校验 | 26 | PASS | 0.282 | 0.761 | BADGE_LOOP_4866d76daeff4350acc48ab28b1f53fe；257 B；SHA-256 25cb392229dc17fa6e4577117044eaa5fcde1972e1d8164597be684bb9774d4f |
| 官方 wheel | 上传、读回与校验 | 27 | PASS | 0.305 | 1.742 | BADGE_LOOP_8634a174d96e48b0a10c7071818ba3b3；2048 B；SHA-256 cb0fe43359b4aff11cf338d77c4ea4651751b54a93c9dfdafe26ccbd2506c20f |
| 官方 wheel | 上传、读回与校验 | 28 | PASS | 0.295 | 5.488 | BADGE_LOOP_0269be147a364032bca0afb47e5a68a2；8192 B；SHA-256 3ed5cbff5c9327c0bde1842e9e45b3120e56e784d54effd3260bb68e30aa8ffc |
| 官方 wheel | 上传、读回与校验 | 29 | PASS | 0.299 | 0.578 | BADGE_LOOP_2b71be98769946759a06a241e2983e1f；64 B；SHA-256 38fd38ee59a9d619a3b17668093f059e974d4615034a80dfe3b282fe69f29927 |
| 官方 wheel | 上传、读回与校验 | 30 | PASS | 0.295 | 0.756 | BADGE_LOOP_2b01b671e5bf43269d02a2767e13076a；257 B；SHA-256 45c5627e831e6af78a9fb5d93c436e1fd630a67ca8c96d98d309bbb422fa3d84 |
| 官方 wheel | Friendly ↔ Raw | 1 | PASS | — | 0.120 | Verified execution in Friendly, Raw, and Friendly again |
| 官方 wheel | 软重启与重连 | 1 | PASS | 0.292 | 0.268 | BADGE_LOOP_79df1bec242a4aa9895227c7502d4bf2；软重启 0.164s；重新连接 0.102s；SOFT_RECONNECTED |
| 官方 wheel | 运行中自动中断及 Raw 握手 | 1 | PASS | 0.281 | 0.140 | BADGE_LOOP_c0b8454f9b0c4772b200d7c8d06fda52；RAW_HANDSHAKE_OK |
| 官方 wheel | Friendly ↔ Raw | 2 | PASS | — | 0.106 | Verified execution in Friendly, Raw, and Friendly again |
| 官方 wheel | 软重启与重连 | 2 | PASS | 0.239 | 0.250 | BADGE_LOOP_d750de7016d443cebcbc1119e6f454cb；软重启 0.146s；重新连接 0.102s；SOFT_RECONNECTED |
| 官方 wheel | 运行中自动中断及 Raw 握手 | 2 | PASS | 0.285 | 0.140 | BADGE_LOOP_3d57f675e50d4f15b4b7714e70220803；RAW_HANDSHAKE_OK |
| 官方 wheel | Friendly ↔ Raw | 3 | PASS | — | 0.108 | Verified execution in Friendly, Raw, and Friendly again |
| 官方 wheel | 软重启与重连 | 3 | PASS | 0.242 | 0.255 | BADGE_LOOP_d7bf4ef65b5f41c7a954f99d141614ef；软重启 0.155s；重新连接 0.099s；SOFT_RECONNECTED |
| 官方 wheel | 运行中自动中断及 Raw 握手 | 3 | PASS | 0.284 | 0.136 | BADGE_LOOP_2dc8b02cb0864a3697c049e5b266b167；RAW_HANDSHAKE_OK |
| 本机安装 | 目录列表 | 1 | PASS | 0.244 | 0.231 | BADGE_LOOP_fd7407f16e324ba0b925fa8c2143c500；ls : ⏎          257 badge_comm_e6373d68bb074eddbea3486808e0257d.bin ⏎          139 boot.py ⏎          105 main.py |
| 本机安装 | 目录列表 | 2 | PASS | 0.284 | 0.214 | BADGE_LOOP_8d02dd6dfd3f423292d4c02074305a1f；ls : ⏎          257 badge_comm_e6373d68bb074eddbea3486808e0257d.bin ⏎          139 boot.py ⏎          105 main.py |
| 本机安装 | 目录列表 | 3 | PASS | 0.293 | 0.200 | BADGE_LOOP_6a8dcf4771a24643982dc1196f45803e；ls : ⏎          257 badge_comm_e6373d68bb074eddbea3486808e0257d.bin ⏎          139 boot.py ⏎          105 main.py |
| 本机安装 | 目录列表 | 4 | PASS | 0.281 | 0.212 | BADGE_LOOP_1b7e58fb33634e4f8c60f29688a78474；ls : ⏎          257 badge_comm_e6373d68bb074eddbea3486808e0257d.bin ⏎          139 boot.py ⏎          105 main.py |
| 本机安装 | 目录列表 | 5 | PASS | 0.299 | 0.378 | BADGE_LOOP_06e358c9f4a64ef3acf8c9c41cc00871；ls : ⏎          257 badge_comm_e6373d68bb074eddbea3486808e0257d.bin ⏎          139 boot.py ⏎          105 main.py |
| 本机安装 | 目录列表 | 6 | PASS | 0.287 | 0.226 | BADGE_LOOP_14edb8e070804c8aa9fa08974ad17af2；ls : ⏎          257 badge_comm_e6373d68bb074eddbea3486808e0257d.bin ⏎          139 boot.py ⏎          105 main.py |
| 本机安装 | 目录列表 | 7 | PASS | 0.288 | 0.223 | BADGE_LOOP_931a8d544b3b446e9455b661bf6be631；ls : ⏎          257 badge_comm_e6373d68bb074eddbea3486808e0257d.bin ⏎          139 boot.py ⏎          105 main.py |
| 本机安装 | 目录列表 | 8 | PASS | 0.283 | 0.204 | BADGE_LOOP_2085574aeff3401d816a4591e5731eb7；ls : ⏎          257 badge_comm_e6373d68bb074eddbea3486808e0257d.bin ⏎          139 boot.py ⏎          105 main.py |
| 本机安装 | 目录列表 | 9 | PASS | 0.282 | 0.230 | BADGE_LOOP_ef2deb18995b45cfae2b9f0ebedf2724；ls : ⏎          257 badge_comm_e6373d68bb074eddbea3486808e0257d.bin ⏎          139 boot.py ⏎          105 main.py |
| 本机安装 | 目录列表 | 10 | PASS | 0.276 | 0.212 | BADGE_LOOP_036664e103314c99ac0d4010cec2e236；ls : ⏎          257 badge_comm_e6373d68bb074eddbea3486808e0257d.bin ⏎          139 boot.py ⏎          105 main.py |
| 本机安装 | 目录列表 | 11 | PASS | 0.292 | 0.222 | BADGE_LOOP_cdcf0e08759342bd9ee525b2fb080dfc；ls : ⏎          257 badge_comm_e6373d68bb074eddbea3486808e0257d.bin ⏎          139 boot.py ⏎          105 main.py |
| 本机安装 | 目录列表 | 12 | PASS | 0.292 | 0.224 | BADGE_LOOP_05db8c736c6a4bd28fcb10692f0466bf；ls : ⏎          257 badge_comm_e6373d68bb074eddbea3486808e0257d.bin ⏎          139 boot.py ⏎          105 main.py |
| 本机安装 | 目录列表 | 13 | PASS | 0.288 | 0.201 | BADGE_LOOP_eebd2baac89e4dabbf1259550753cb12；ls : ⏎          257 badge_comm_e6373d68bb074eddbea3486808e0257d.bin ⏎          139 boot.py ⏎          105 main.py |
| 本机安装 | 目录列表 | 14 | PASS | 0.286 | 0.223 | BADGE_LOOP_f21fe09c954b432ab093a937062ff6ce；ls : ⏎          257 badge_comm_e6373d68bb074eddbea3486808e0257d.bin ⏎          139 boot.py ⏎          105 main.py |
| 本机安装 | 目录列表 | 15 | PASS | 0.278 | 0.197 | BADGE_LOOP_b2d9f784490d4cd6a1669c42e5693359；ls : ⏎          257 badge_comm_e6373d68bb074eddbea3486808e0257d.bin ⏎          139 boot.py ⏎          105 main.py |
| 本机安装 | 目录列表 | 16 | PASS | 0.277 | 0.217 | BADGE_LOOP_1b610218ee2742c69df04b08f78336a3；ls : ⏎          257 badge_comm_e6373d68bb074eddbea3486808e0257d.bin ⏎          139 boot.py ⏎          105 main.py |
| 本机安装 | 目录列表 | 17 | PASS | 0.281 | 0.229 | BADGE_LOOP_b4808601bada4eae83f6c8201f0b7718；ls : ⏎          257 badge_comm_e6373d68bb074eddbea3486808e0257d.bin ⏎          139 boot.py ⏎          105 main.py |
| 本机安装 | 目录列表 | 18 | PASS | 0.313 | 0.217 | BADGE_LOOP_86457a71d04b46199adc1fbd3d017b02；ls : ⏎          257 badge_comm_e6373d68bb074eddbea3486808e0257d.bin ⏎          139 boot.py ⏎          105 main.py |
| 本机安装 | 目录列表 | 19 | PASS | 0.298 | 0.232 | BADGE_LOOP_426ed77ec317463d841dfbf6a810efc9；ls : ⏎          257 badge_comm_e6373d68bb074eddbea3486808e0257d.bin ⏎          139 boot.py ⏎          105 main.py |
| 本机安装 | 目录列表 | 20 | PASS | 0.297 | 0.217 | BADGE_LOOP_131a974443434bcc85c3e620fbe084f3；ls : ⏎          257 badge_comm_e6373d68bb074eddbea3486808e0257d.bin ⏎          139 boot.py ⏎          105 main.py |
| 本机安装 | 目录列表 | 21 | PASS | 0.298 | 0.220 | BADGE_LOOP_108824220b424db88de175e407ae6c59；ls : ⏎          257 badge_comm_e6373d68bb074eddbea3486808e0257d.bin ⏎          139 boot.py ⏎          105 main.py |
| 本机安装 | 目录列表 | 22 | PASS | 0.297 | 0.218 | BADGE_LOOP_a57a9f8802eb44249aae5f0e36c99e18；ls : ⏎          257 badge_comm_e6373d68bb074eddbea3486808e0257d.bin ⏎          139 boot.py ⏎          105 main.py |
| 本机安装 | 目录列表 | 23 | PASS | 0.296 | 0.203 | BADGE_LOOP_45226eae3ad14f7d9dd2a9c6c5cdbb13；ls : ⏎          257 badge_comm_e6373d68bb074eddbea3486808e0257d.bin ⏎          139 boot.py ⏎          105 main.py |
| 本机安装 | 目录列表 | 24 | PASS | 0.297 | 0.219 | BADGE_LOOP_01ca105bc2424ffc9989222e57367a09；ls : ⏎          257 badge_comm_e6373d68bb074eddbea3486808e0257d.bin ⏎          139 boot.py ⏎          105 main.py |
| 本机安装 | 目录列表 | 25 | PASS | 0.299 | 0.235 | BADGE_LOOP_2ae4b24a70c1488dbccc9f398280fd01；ls : ⏎          257 badge_comm_e6373d68bb074eddbea3486808e0257d.bin ⏎          139 boot.py ⏎          105 main.py |
| 本机安装 | 目录列表 | 26 | PASS | 0.294 | 0.218 | BADGE_LOOP_0179cddebe894d15b303ca6195ee85ec；ls : ⏎          257 badge_comm_e6373d68bb074eddbea3486808e0257d.bin ⏎          139 boot.py ⏎          105 main.py |
| 本机安装 | 目录列表 | 27 | PASS | 0.292 | 0.220 | BADGE_LOOP_3504dc57dc1a4f4e94e27cc14a7ec794；ls : ⏎          257 badge_comm_e6373d68bb074eddbea3486808e0257d.bin ⏎          139 boot.py ⏎          105 main.py |
| 本机安装 | 目录列表 | 28 | PASS | 0.296 | 0.204 | BADGE_LOOP_5974dd525d3145b78c626cdfae8c22b8；ls : ⏎          257 badge_comm_e6373d68bb074eddbea3486808e0257d.bin ⏎          139 boot.py ⏎          105 main.py |
| 本机安装 | 目录列表 | 29 | PASS | 0.293 | 0.221 | BADGE_LOOP_8b6681064bb3493381f65acad80ef983；ls : ⏎          257 badge_comm_e6373d68bb074eddbea3486808e0257d.bin ⏎          139 boot.py ⏎          105 main.py |
| 本机安装 | 目录列表 | 30 | PASS | 0.298 | 0.223 | BADGE_LOOP_170fb33c7d6d41a18102316b0a4e35bc；ls : ⏎          257 badge_comm_e6373d68bb074eddbea3486808e0257d.bin ⏎          139 boot.py ⏎          105 main.py |
| 本机安装 | 上传、读回与校验 | 1 | PASS | 0.299 | 0.583 | BADGE_LOOP_472afd911f874944b7b95d033f6f3c4c；64 B；SHA-256 e8d2974810e893d5fd5c031442930c892cdae582fac44e6b0987fdda30b9145f |
| 本机安装 | 上传、读回与校验 | 2 | PASS | 0.292 | 0.746 | BADGE_LOOP_2faa10ad506d4d09b3c13d03061d9e48；257 B；SHA-256 473fbc6086b97a68be6289c6006c52d802c6d962ec5d8e81ee2ae4a229db24c8 |
| 本机安装 | 上传、读回与校验 | 3 | PASS | 0.310 | 1.770 | BADGE_LOOP_1dcbb19204924b82a1ae3d8cdba0136a；2048 B；SHA-256 c77246cd99b3e7dd45530ea9a08adc995061c00dad4eb2cd7d82ec4960683b33 |
| 本机安装 | 上传、读回与校验 | 4 | PASS | 0.298 | 5.524 | BADGE_LOOP_58df23d4cce24e019789d0be43a363f6；8192 B；SHA-256 bd24b13890b1abcb0550ac0e031e968747807134603ef28864c6e9c7b75d347b |
| 本机安装 | 上传、读回与校验 | 5 | PASS | 0.309 | 0.590 | BADGE_LOOP_5734dfdd96ef4482b73c28d79e8a792e；64 B；SHA-256 e3d5026506c9271fc5e376cc0100a1c9113c46f332b98584d20e5a1e8949bb52 |
| 本机安装 | 上传、读回与校验 | 6 | PASS | 0.302 | 0.752 | BADGE_LOOP_9d0ce6a92dd9456dbc2c97c2aec35861；257 B；SHA-256 1ad2a369d4e62c21fc51658e6666aacd9202b52dfa767654fd1c0af572fed907 |
| 本机安装 | 上传、读回与校验 | 7 | PASS | 0.304 | 1.785 | BADGE_LOOP_55872085e31b466d8054cca80b270e4c；2048 B；SHA-256 65ce7b60cdcea4227899652db9d3247b053f2fbd1a113271e37ca79559766044 |
| 本机安装 | 上传、读回与校验 | 8 | PASS | 0.310 | 5.467 | BADGE_LOOP_693dd6e775594a25b92631f1e8f89082；8192 B；SHA-256 c1b08f57a686b14e4176d3eaac620887a7a291b4a3240861b945888192aeba80 |
| 本机安装 | 上传、读回与校验 | 9 | PASS | 0.315 | 0.622 | BADGE_LOOP_6792f3321a0a44e7b7182620306f7ee3；64 B；SHA-256 68e1d597d2580f3332daa5bf9e1bac9c1c681cf11a4bf888a3f7aa2bf284d5cd |
| 本机安装 | 上传、读回与校验 | 10 | PASS | 0.296 | 0.766 | BADGE_LOOP_d276c9bc64994fdf9f9ea36a33452f91；257 B；SHA-256 241f1f4b6bfbed77f2ebe510a007513a699cb02ba1fa2677f7e266c400695418 |
| 本机安装 | 上传、读回与校验 | 11 | PASS | 0.310 | 1.940 | BADGE_LOOP_18508e76e7db450196c2faf5fd502e89；2048 B；SHA-256 7b6609f79bb6b037e3dddbab06915fd720161b0972048dcfb4bd02c53e960ad3 |
| 本机安装 | 上传、读回与校验 | 12 | PASS | 0.259 | 5.450 | BADGE_LOOP_a4d72b67e39b437a9669f31fec8a8c0f；8192 B；SHA-256 1528ea2403d5184812e8f16178484105eb04025499b81256fa98dd84679cad67 |
| 本机安装 | 上传、读回与校验 | 13 | PASS | 0.263 | 0.506 | BADGE_LOOP_23be5f0bbc94402fb43c14556392a476；64 B；SHA-256 b6367c6e60d1e5f4e690f7d502d2e191a5370d1c9f62d5ecf5dc59c380d45ce3 |
| 本机安装 | 上传、读回与校验 | 14 | PASS | 0.260 | 0.665 | BADGE_LOOP_3d4036305be541ea95a60388e427f1b7；257 B；SHA-256 5e0c8beb91b2e3e2cb0236166bbec6d089af81bc512ebe7fa8f4565afdaba3ab |
| 本机安装 | 上传、读回与校验 | 15 | PASS | 0.267 | 1.712 | BADGE_LOOP_0ed644bdf320424f97d6b83d3d500e8e；2048 B；SHA-256 6d04bc2d5480f31c4d43c5793c704209095db5336100055ebff69b826cffdb63 |
| 本机安装 | 上传、读回与校验 | 16 | PASS | 0.269 | 5.401 | BADGE_LOOP_0767f68ed5b343e5bab273b4a2870cf2；8192 B；SHA-256 4bc78b5d1b76f593153d7fded54b4d494e57bedec513fcc70ba06f584c72302e |
| 本机安装 | 上传、读回与校验 | 17 | PASS | 0.268 | 0.526 | BADGE_LOOP_f7da3edf0b1e4459938630e48c7bbba5；64 B；SHA-256 956655b4e31f27016e2874e931a6a3441debfbf785f0b424f1ac1a9269b899b4 |
| 本机安装 | 上传、读回与校验 | 18 | PASS | 0.266 | 0.683 | BADGE_LOOP_d451891c135948df9c5511e7271a6106；257 B；SHA-256 9e27be6391e37555cb6b47f4b56f85d4bc590dd4483a77ea128cd61dcf479540 |
| 本机安装 | 上传、读回与校验 | 19 | PASS | 0.276 | 1.727 | BADGE_LOOP_e2f85e5f231b44a18ef47a2a19d16365；2048 B；SHA-256 34ea1874e41e8b0c5483291ac061f3d8daa3f3dd58eb05471a8eaccfa4205bf5 |
| 本机安装 | 上传、读回与校验 | 20 | PASS | 0.277 | 5.469 | BADGE_LOOP_c6ec4a4333ee4d36ab1f11ff7d65f50e；8192 B；SHA-256 17cdc66130d64a1baba3fc5338a9281aec28d36f6ec77c5a1ab878622005916e |
| 本机安装 | 上传、读回与校验 | 21 | PASS | 0.266 | 0.522 | BADGE_LOOP_cc65315cfde54b11baa2b9ed23464b0e；64 B；SHA-256 c2fdd7260a43cf2a70258846b4ef6e37289e288da49f6d1df494970039cd0ce4 |
| 本机安装 | 上传、读回与校验 | 22 | PASS | 0.269 | 0.682 | BADGE_LOOP_cee1b446151c4eb9bd2fd536e00ed7b0；257 B；SHA-256 41eaf425d52e3185b9d486fb2b1c6b39febf3f75c20f9fecb15bba51811753f0 |
| 本机安装 | 上传、读回与校验 | 23 | PASS | 0.271 | 1.753 | BADGE_LOOP_e2d5c75f3e04466891fce97fd2d7f33c；2048 B；SHA-256 6c0aabbbabd7ce8936c811c8f6c5b14b14fdbb448374e75b538a8510c7733bc6 |
| 本机安装 | 上传、读回与校验 | 24 | PASS | 0.271 | 5.345 | BADGE_LOOP_f930739a75344712a99bce7615b5d46e；8192 B；SHA-256 2eda64952033888131433007d0e1550c468842350feac7527bfa5c157d56cbc0 |
| 本机安装 | 上传、读回与校验 | 25 | PASS | 0.273 | 0.558 | BADGE_LOOP_a2dc9ddec29e42e28b4df1e42f250022；64 B；SHA-256 7fcad573fd4cae2569b47185a9589e941d76d12be091318f2f08ff72cced9c1c |
| 本机安装 | 上传、读回与校验 | 26 | PASS | 0.273 | 0.697 | BADGE_LOOP_28d63f63a5a44a2e9fe7c7347c6a515e；257 B；SHA-256 25cb392229dc17fa6e4577117044eaa5fcde1972e1d8164597be684bb9774d4f |
| 本机安装 | 上传、读回与校验 | 27 | PASS | 0.273 | 1.748 | BADGE_LOOP_48c93cd5cff94c4f8ed5e00c82fa97ed；2048 B；SHA-256 cb0fe43359b4aff11cf338d77c4ea4651751b54a93c9dfdafe26ccbd2506c20f |
| 本机安装 | 上传、读回与校验 | 28 | PASS | 0.270 | 5.419 | BADGE_LOOP_db831e653b0d4f6fa9fb3d7a2c4fb758；8192 B；SHA-256 3ed5cbff5c9327c0bde1842e9e45b3120e56e784d54effd3260bb68e30aa8ffc |
| 本机安装 | 上传、读回与校验 | 29 | PASS | 0.283 | 0.580 | BADGE_LOOP_2b7c9b98f2f54bf6a85913d1ab6a331e；64 B；SHA-256 38fd38ee59a9d619a3b17668093f059e974d4615034a80dfe3b282fe69f29927 |
| 本机安装 | 上传、读回与校验 | 30 | PASS | 0.271 | 0.733 | BADGE_LOOP_07ef9bc758c44938b3d94b255f7e3014；257 B；SHA-256 45c5627e831e6af78a9fb5d93c436e1fd630a67ca8c96d98d309bbb422fa3d84 |
| 本机安装 | Friendly ↔ Raw | 1 | PASS | — | 0.117 | Verified execution in Friendly, Raw, and Friendly again |
| 本机安装 | 软重启与重连 | 1 | PASS | 0.273 | 0.231 | BADGE_LOOP_90a1b33665944e24b0b4f8403ab1c358；软重启 0.131s；重新连接 0.098s；SOFT_RECONNECTED |
| 本机安装 | 运行中自动中断及 Raw 握手 | 1 | PASS | 0.263 | 0.124 | BADGE_LOOP_617469f89d72434e83250081ab0d7819；RAW_HANDSHAKE_OK |
| 本机安装 | Friendly ↔ Raw | 2 | PASS | — | 0.106 | Verified execution in Friendly, Raw, and Friendly again |
| 本机安装 | 软重启与重连 | 2 | PASS | 0.235 | 0.246 | BADGE_LOOP_2f99358d303c471e960ab9ccb49e92a1；软重启 0.143s；重新连接 0.101s；SOFT_RECONNECTED |
| 本机安装 | 运行中自动中断及 Raw 握手 | 2 | PASS | 0.265 | 0.137 | BADGE_LOOP_109c4a36b89d4f86bb7798d082dec209；RAW_HANDSHAKE_OK |
| 本机安装 | Friendly ↔ Raw | 3 | PASS | — | 0.105 | Verified execution in Friendly, Raw, and Friendly again |
| 本机安装 | 软重启与重连 | 3 | PASS | 0.238 | 0.248 | BADGE_LOOP_8bf959bbe1c84e1ba02f2dbdabd0b5e1；软重启 0.144s；重新连接 0.102s；SOFT_RECONNECTED |
| 本机安装 | 运行中自动中断及 Raw 握手 | 3 | PASS | 0.264 | 0.145 | BADGE_LOOP_6473863aef0043bcbed1b5195abf6207；RAW_HANDSHAKE_OK |
| 收尾 | 删除并确认临时文件 | 1 | PASS | — | 0.209 | CLEAN |
| 官方 wheel | 硬重启与 USB 重枚举 | 1 | PASS | 0.276 | 1.384 | BADGE_LOOP_8369c32857f54f83b2806c15af6607d0；0.000s 0x100164f95 → 0.943s 0x1001650ea；新串口打开 0.080s；SERIAL_RECONNECTED |
