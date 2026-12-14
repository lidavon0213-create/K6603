param([string]$Gcc = 'gcc')

$ErrorActionPreference = 'Stop'
$projectRoot = (Resolve-Path (Join-Path $PSScriptRoot '..\..')).Path
Push-Location $projectRoot
try {
    # 仅在主机测试构建中把硬件接口映射到 Test_ 替身；芯片固件不使用这些宏。
    & $Gcc -std=c99 -Wall -Wextra -Werror -Ibootloader `
        '-DOta_HwRead=Test_Ota_HwRead' `
        '-DOta_HwWrite=Test_Ota_HwWrite' `
        '-DOta_HwLoad=Test_Ota_HwLoad' `
        '-DOta_HwSave=Test_Ota_HwSave' `
        '-DOta_HwSend=Test_Ota_HwSend' `
        '-DOta_HwClearRequest=Test_Ota_HwClearRequest' `
        bootloader/tests/test_ota.c bootloader/ota_protocol.c `
        -o bootloader/tests/test_ota.exe
    if ($LASTEXITCODE -ne 0) { throw 'OTA 主机测试编译失败' }
    & 'bootloader\tests\test_ota.exe'
    if ($LASTEXITCODE -ne 0) { throw 'OTA 主机测试失败' }
} finally {
    Pop-Location
}
