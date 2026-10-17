# 出厂合并工程已迁移

应用工程 `test_uart.uvproj` 现在只生成应用区 HEX：`ota_app_build/f06_ota_app.hex`。其数据地址被检查为 `0x0800～0x1FFF`，可作为能解析 Intel HEX 的 OTA 上位机的固件输入；它本身不包含 Bootloader。

需要一次烧录 Bootloader 与应用时，请使用独立的[出厂合并工程](../../../factory/README.md)。不要使用此目录中以前生成的 `f06_factory_combined.hex` 或 `.bin`；它们已经不再由应用工程更新。
