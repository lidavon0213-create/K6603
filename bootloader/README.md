# F06 2 KB 串口 Bootloader

本目录是独立 Bootloader 工程，不修改现有应用。链接布局为 Bootloader `0x0000–0x07FF`、应用 `0x0800–0x1FFF`。2026-10-16 使用 Keil C51/A51/LX51 的 `OPTIMIZE(11,SIZE)` 命令行构建结果：代码 **1888/2048 字节**；DATA 155 字节、XDATA 256 字节。HEX 最后一个代码地址为 `0x076C`，到分区边界还余 147 字节，构建脚本会拒绝任何越过 `0x07FF` 的数据记录。

本版采用[当前串口 OTA 协议](../docs/F06_串口OTA通信协议_当前版.md)，保留 `HELLO`、`BEGIN`、`DATA`、`END`、`ACTIVATE`，不支持 `STATUS` 与 `ABORT`。OTA 串口为 UART0：P16 发送、P17 接收，115200 bps、8N1；按官方 F06 SDK 使用 8 MHz 系统时钟和 BRR=69。跳转应用前恢复 P16/P17 为普通 IO，应用原本的按键和 P21 串口发送配置不变。帧中不再有 `VER`，`BEGIN` 负载只包含镜像长度和 SUM16，不含产品 ID 或固件版本；`HELLO` 成功应答只返回状态码和镜像状态，不返回产品 ID 或应用区信息。UART0 接收中断写入 256 字节 XDATA 环形缓冲（有效容量 255 字节），主循环使用 105 字节 IDATA 帧缓冲区解析协议和写 Flash；每包 `DATA` 最多传 96 字节固件。固定向量 `0x0053` 按被中断程序地址分流到 Bootloader 接收处理或应用 `0x0853`，上位机仍须逐包等待应答。帧使用 8 位字节累加和，整包使用 16 位字节累加和。重复 `DATA` 仅比较序号、偏移、长度和帧累加和，不再读回 Flash 核对内容；不同数据发生 SUM8 碰撞时可能被误判为重传并收到成功应答。首次 `DATA` 写入仍逐字节读回校验。`BEGIN` 后先将 EEPROM 单记录标记为升级中，再写应用区；`END` 核对整包累加和后提交有效标记。复位后若 `0x8200=FF` 且 `0x0800=02`，允许出厂烧录应用启动；`0x8200=5B` 禁止启动；`0x8200=A6` 仍须核对长度和整包 SUM16。出厂分支不校验应用剩余字节，烧录器必须读回校验。旧版串口帧不兼容；累加和的检错能力弱，单记录也不具备冗余纠错或旧固件回滚能力。

96 字节数据包配置下，Keil 将堆栈起点放在 IDATA `0x9A`，到 `0xFF` 尚有 102 字节；链接通过不等于已验证运行时堆栈峰值。增加包长前，应在芯片上测量最深调用叠加 UART 中断时的堆栈高水位。

底层 IAP 写入参照官方 SDK 的解锁、区域选择、编程触发、读回和锁定顺序；写后不一致时，主 Flash 最多尝试 2 次，EEPROM 最多尝试 3 次，避免官方 EEPROM 示例无限重试导致 Bootloader 卡死。写入后使用 `IAP_PR=0x53` 锁定并检查读回；EEPROM 地址仍为官方 Demo 使用的 `0x8200` 起。IAP 硬件时序及 EEPROM 读写仍需芯片实测。

运行 `powershell -NoProfile -ExecutionPolicy Bypass -File bootloader/build.ps1` 进行 Keil 构建及 HEX 范围检查。运行 `powershell -NoProfile -ExecutionPolicy Bypass -File bootloader/tests/run_tests.ps1` 执行主机侧协议测试。测试替身采用 `Test_Ota_Hw*` 名称，仅在测试构建时映射硬件接口，避免 VS Code 将固件调用误跳到测试实现。构建产物默认不纳入版本管理。

也可用 Keil µVision 打开本目录的 `f06_bootloader.uvproj`，选择 `f06_bootloader` 目标并按 F7 构建。这个独立工程只包含 Bootloader 的启动汇编、向量表和三个 C 文件；代码区为 `0x0000–0x07FF`，输出在 `keil_build/`，不包含应用工程的 `main.c`。本次 µVision 重建为 1872/2048 字节，生成的 HEX 最高地址为 `0x075E`；与命令行构建体积略有差异，两种构建都必须分别检查边界。若只想查看启动流程，可在 Keil 仿真中从复位地址单步；仿真不能代替 F06 芯片的 UART、EEPROM 和 IAP 实测。

烧录前必须独立执行 `powershell -NoProfile -ExecutionPolicy Bypass -File bootloader/check_hex.ps1`，确认输出为 `HEX 地址检查通过` 后，才使用 `bootloader/keil_build/f06_bootloader.hex`。Bootloader 的实际链接范围写在 Keil 工程的 `Lx51/MiscControls` 中：`CODE(0x0000-0x07FF)`；构建后也会自动运行同一 HEX 检查脚本。Keil 可能将 Target 页面上的 IROM 大小回写为芯片完整的 `0x2000`，所以不能只依赖该页面判断 Bootloader 是否越界。仅看 `code=1872` 也不够，因为代码体积不能证明绝对地址没有越界。Keil 的用户命令失败不一定让构建状态变为失败，因此烧录前仍需独立检查。HEX 地址合格只证明文件的数据地址范围，不能证明烧录器不会执行整片擦除；更新应用时还需核对烧录工具的擦除范围、芯片保护配置及烧录后读回结果。

**不可直接量产烧录。** 仍需设置并读回 CFG_WORD3，使 `0x0000–0x07FF` 禁止 IAP 改写、`0x0800–0x1FFF` 允许 IAP；应用程序须按 `0x0800` 链接并核对中断向量。EEPROM IAP、供电/欠压、UART 时序、断电点和应用跳转均未做芯片实测。任何代码、编译选项或库版本变化都必须重新运行体积与地址检查。
