# F06 Bootloader 第一步实施计划

> 归档说明：2 KB 精简实现现采用 [无版本字段协议](../../F06_串口OTA通信协议_当前版.md)；下文的 CRC32、CRC16 帧、冗余 EEPROM 记录、STATUS/ABORT 等为原计划，不代表当前代码。

> 实施方式：当前会话内实现；仅改动独立 Bootloader 工程与测试，不改动现有应用源码和既有协议文件。

**目标：** 按《F06 串口 OTA 通信协议 V1.0》实现可编译、可测试的 SUM08F06 串口 Bootloader，固定占用 `0x0000–0x07FF`，仅允许改写 `0x0800–0x1FFF`。

**架构：** Bootloader 独立编译，从复位向量启动；UART0 使用 P01/P21、9600 8N1、停止等待。协议解析与硬件存储操作分离。应用中断向量由 Bootloader 固定转发，应用需在后续第三步按 `0x0800` 链接。

**技术栈：** Keil C51/A51、SUM08F06 寄存器、主机 C 测试。

**规格：** [F06 串口 OTA 通信协议 V1.0](../../F06_串口OTA通信协议_V1.0.md)。

## 全局约束

- Bootloader 程序区 `0x0000–0x07FF`，应用区 `0x0800–0x1FFF`，应用区最大 6144 字节。
- 协议帧最大 73 字节，负载最大 64 字节；`DATA` 数据最大 62 字节。
- CRC16 为 CCITT-FALSE；整包 CRC32 为 ISO-HDLC；多字节整数小端。
- 应用有效状态必须在 EEPROM 中可靠提交；未确认“升级中”记录前禁止写应用 Flash。
- 当前阶段不改现有应用、不烧录芯片；配置字保护与应用镜像链接在第二、三步验证。

## 重点审查

- 越界、整数回绕与 Bootloader 自写入：任何请求都不得触发 `0x0000–0x07FF` 或 `0x2000` 及以上地址的 IAP。
- 掉电中断：已开始写入的镜像不能被误判为有效应用。
- 重复包：丢失 ACK 后重发不得再次编程同一数据。
- UART 错帧与超时：解析器必须重新同步，不能把残包当成命令。
- 代码体积：链接代码必须不超过 2048 字节；超出即报告，不调整分区。

## 任务 1：协议核心与主机测试

**文件：** 新建 `bootloader/ota_protocol.h`、`bootloader/ota_protocol.c`、`bootloader/tests/test_ota_protocol.c`。

**接口：** `ota_reset()`、`ota_input_byte(unsigned char)`、`ota_timeout()`；平台向核心提供 UART 发送、Flash 读写和 EEPROM 状态读写接口。

- [ ] 先写 CRC16、帧解析、命令顺序、范围校验及重复包的失败测试。
- [ ] 运行主机测试，确认因功能缺失而失败。
- [ ] 实现最小协议核心，再运行全部主机测试至通过。

## 任务 2：芯片存储与断电状态

**文件：** 新建 `bootloader/ota_storage.c`、`bootloader/ota_storage.h`，扩展主机测试。

**接口：** `ota_storage_read()`、`ota_storage_begin()`、`ota_storage_write()`、`ota_storage_commit()`；所有写入经过独立的地址检查。

- [ ] 先写越界、未提交升级标记、Flash 读回错误和有效状态提交失败的测试。
- [ ] 运行测试确认失败。
- [ ] 实现 EEPROM 冗余记录、应用 Flash 单字节写入和读回、整包 CRC32 校验。
- [ ] 运行测试并检查烧录地址始终局限于应用区。

## 任务 3：启动、中断向量与构建

**文件：** 新建 `bootloader/boot_main.c`、`bootloader/boot_vectors.a51`、`bootloader/build.ps1`、`bootloader/README.md`。

**接口：** `main()` 初始化 UART、决定停留 Bootloader 或启动已验证应用；固定向量转发到应用 `0x0800 + 向量偏移`。

- [ ] 先增加可检查启动状态、向量地址和链接边界的构建验证。
- [ ] 运行验证确认尚未满足。
- [ ] 实现启动与 UART 轮询、向量转发、Keil 命令行构建。
- [ ] 运行主机测试和 Keil 构建，检查无编译错误、代码 ≤2048 字节、HEX 不进入应用区。

## 交付界限

只有编译、主机测试和 HEX 地址检查通过时，才称第一步“代码完成”。硬件上的 EEPROM IAP、配置字保护、供电边界和升级后应用运行仍需第二、三步及实机验证。
