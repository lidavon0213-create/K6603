# F06 三个独立 Keil 工程

本版本以 `F06_game_OTA_1.1` 为共同源码根目录。Bootloader 工程和应用工程各自链接、各自生成 HEX；任一子工程编译成功后会自动同步出厂 HEX，不复制源码。出厂工程单独构建时对两个子工程执行增量构建，不强制全部重编。

| 工程 | Keil 项目 | 构建产物 | HEX 数据地址 |
| --- | --- | --- | --- |
| Bootloader | `../bootloader/f06_bootloader.uvproj` | `../bootloader/keil_build/f06_bootloader.hex` | `0x0000～0x07FF` |
| 应用层 | `../1_demo/Project/prj/test_uart.uvproj` | `../1_demo/Project/prj/ota_app_build/f06_ota_app.hex` | `0x0800～0x1FFF` |
| 出厂合并 | `f06_factory_combined.uvproj` | `factory_build/f06_factory_combined.hex` | 两区合并，最大到 `0x1FFF` |

分别打开工程、选择默认目标并按 F7。编译 Bootloader 或应用工程时，构建后步骤会先检查本分区 HEX，再调用出厂工程合并当前两份 HEX；不会重新编译未修改的另一分区。直接在出厂工程按 F7 时，会对两个子工程执行 Keil 增量构建。合并时检查两份 HEX 的地址，再生成 `factory_image.inc`；Keil 将它与 `factory_image.a51` 组装链接为真正的出厂镜像，并生成 `factory_build/f06_factory_combined.hex`。构建末尾还会把该 HEX 与两个工程的当前输出逐字节比较。**校验通过后，可在出厂工程中按 F8 下载完整镜像**；也可将同一个 HEX 交给量产烧录器。不要用 Bootloader 工程和应用工程连续 F8 来代替出厂下载，因为烧录驱动可能每次整片擦除。

出厂工程还生成固定 8192 字节的 `factory_build/f06_factory_combined.bin`，未使用地址填 `FF`。`factory_reference.ref` 只是合并校验用的中间文件，不是需要下载的固件。若修改了 Bootloader 或应用源码，应先在相应工程按 F7，确认输出含“出厂 HEX 已同步”，然后在出厂工程按 F8；直接按 F8 可能下载上一次构建的镜像。首次使用时，两个子工程的 HEX 必须都已存在；缺失时先在出厂工程按 F7。

Keil F8 的配置字文件为 `CodeOption.bin`。已按照“量产烧录器烧入后可正常工作”的 WRT 模板，把工程目录和 `factory_build` 输出目录的两份文件统一为 `CFG_WORD0～4 = FF BF DF FF 8F`；芯片读回中的个体数据没有复制进去。F7 会重新同步并检查这两份文件及 Keil 的 `Include Code Option`、擦除、编程和校验设置。修改下载设置后应关闭并重新打开出厂 Keil 工程；F8 后断电重上电，再使用烧录器读回配置数据，与正常工作的芯片对比。仅有 F7 成功或主 Flash 校验通过，不能证明 F8 已写入配置字。

应用 HEX 只有应用区地址，可作为能解析 Intel HEX 的 OTA 上位机输入。上位机应把 HEX 的地址 `0x0800` 映射为 OTA 偏移 `0x0000`，对记录间空洞填 `FF`，一直处理到最高有效地址，并按这些固件字节计算镜像长度与 SUM16。**不能把 HEX 文件中的 ASCII 字符直接作为 DATA 负载发送。**

独立编译 Bootloader 时，工程的链接范围与 `check_hex.ps1` 会限制代码不越过 `0x07FF`。独立编译应用时，代码和常量都限制在 `0x0800～0x1FFF`，`check_app_hex.ps1` 会检查实际 HEX 数据地址、入口和中断向量。出厂合并脚本还会检查两份 HEX 的记录校验和、结束记录、重复地址与区域边界。上述限制仅约束**文件内容**；烧录器是否整片擦除不由 HEX 地址决定。

当前出厂合并 HEX 只适用于 EEPROM `0x8200=FF` 的新芯片。它只包含主 Flash，不含 EEPROM 或芯片配置字；旧芯片重烧暂不支持。Keil F8 使用与 Bootloader 工程相同的 `MPT51.DLL` 下载驱动；烧录后须分别读回主 Flash 与配置字。当前沿用可运行模板的 `CFG_WORD3=FF`，**尚未对 Bootloader 的 2 KB 区域启用 IAP 保护**；保护配置需另行实测后才能用于量产。自动构建通过不等于芯片实测通过。
