# F06 当前应用工程接入串口 OTA

## 已完成的工程改动

- `1_demo/Project/prj/test_uart.uvproj` 已改为 `fun_ota_app` 目标：可用代码区 `0x0800–0x1FFF`，中断向量偏移 `0x0800`，输出放在 `ota_app_build` 目录。
- `StartUp/STARTUP_F06_APP_0800.A51` 提供位于 `0x0800` 的应用启动入口，保留原启动文件的 RAM 初始化及 HRC 校准步骤。
- `1_demo/Project/prj/build_ota_app.ps1` 使用当前工程的全部源文件独立构建，检查 HEX 地址、启动入口、中断向量，并把应用区空洞填充 `FF` 后生成连续 BIN 和 16 位字节累加和。现有 `main.c` 的用户改动没有被覆盖。

## 构建与查看效果

在仓库根目录执行：

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File bootloader/build.ps1
powershell -NoProfile -ExecutionPolicy Bypass -File 1_demo/Project/prj/build_ota_app.ps1
```

本次命令行验证结果：Bootloader 为 1706/2048 字节，协议测试通过。应用构建目前在 `1_demo/Project/src/main.c` 第 22 行报 C141 语法错误：该行现为 `-void main()`，属于已有用户改动，本次未修改。因此没有生成可验证的新应用 BIN，也没有当前应用的长度或累加和值；修正该行并重新构建后，以脚本输出为准。

应用构建成功后，OTA 要发送新生成的 `1_demo/Project/prj/ota_app_build/f06_ota_app.bin`，不能使用目录中可能残留的旧 BIN、旧 `main.hex` 或从 `0x0000` 开始的整片镜像。按 [当前串口 OTA 协议](F06_串口OTA通信协议_当前版.md) 发 `HELLO → BEGIN → DATA → END → ACTIVATE`；帧中没有版本字段，帧尾使用 8 位累加和，`BEGIN` 只发送镜像长度和 16 位累加和，不再携带产品 ID。设备必须使用新 Bootloader；含版本字段的旧帧、含产品 ID 的旧 BEGIN 均不兼容，CRC32 版本的 EEPROM 有效标记也不会被识别。

## 尚不能把编译通过等同于实机可用

当前没有连接芯片运行验证。烧录前仍须配置并读回 `CFG_WORD3`：保护 `0x0000–0x07FF` 的 Bootloader 块，同时允许改写 `0x0800–0x1FFF`。还须实测 EEPROM `0x8200` 状态记录、Bootloader 的 UART P17/P16 连线及电平、断电恢复、应用启动和中断转发。应用继续把 P16/P17 用作按键输入，Bootloader 会在跳转前撤销 UART 复用；应用自己的 P21 串口发送配置未改。Keil 图形界面工程设置已同步，但本次实际通过的是命令行 C51/A51/LX51 构建；图形界面构建结果请打开目标 `fun_ota_app` 后复核。原工程目录中的旧 `main.hex` 不随本次构建更新，不应用作 OTA 包。
