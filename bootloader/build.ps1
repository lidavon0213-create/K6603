param(
    [string]$KeilBin = 'D:\Keil_v5\C51\BIN'
)

$ErrorActionPreference = 'Stop'
$projectRoot = (Resolve-Path (Join-Path $PSScriptRoot '..')).Path

function Invoke-Keil {
    param([string]$Tool, [string[]]$Arguments)
    $output = & (Join-Path $KeilBin $Tool) @Arguments 2>&1
    $output | ForEach-Object { Write-Host $_ }
    if ($LASTEXITCODE -ne 0) { throw "$Tool 执行失败，退出码 $LASTEXITCODE" }
    return ($output -join "`n")
}

Push-Location $projectRoot
try {
    foreach ($source in @('boot_main', 'boot_startup', 'ota_protocol', 'ota_storage')) {
        $includes = if ($source -eq 'ota_protocol') { 'INCDIR(bootloader)' }
                    else { 'INCDIR(bootloader,2_CMSIS,Library\Include)' }
        Invoke-Keil 'C51.EXE' @("bootloader\$source.c", $includes,
            "OBJECT(bootloader\$source.obj)", 'OPTIMIZE(11,SIZE)') | Out-Null
    }
    Invoke-Keil 'A51.EXE' @('bootloader\STARTUP_F06_OTA.A51',
        'OBJECT(bootloader\startup_ota.obj)') | Out-Null
    Invoke-Keil 'A51.EXE' @('bootloader\boot_vectors.a51',
        'OBJECT(bootloader\boot_vectors.obj)') | Out-Null
    $link = Invoke-Keil 'LX51.EXE' @(
        'bootloader\startup_ota.obj,bootloader\boot_vectors.obj,bootloader\boot_main.obj,bootloader\boot_startup.obj,bootloader\ota_protocol.obj,bootloader\ota_storage.obj',
        'TO bootloader\f06_bootloader', 'REMOVEUNUSED')
    if ($link -notmatch 'Program Size:.*code=(\d+)') {
        throw '无法从链接输出读取代码体积'
    }
    $codeSize = [int]$Matches[1]
    if ($codeSize -gt 2048) { throw "代码体积 $codeSize 字节，超过 2 KB 保护区" }

    Invoke-Keil 'OHX51.EXE' @('bootloader\f06_bootloader',
        'HEXFILE(bootloader\f06_bootloader.hex)') | Out-Null
    $dataRecords = 0
    foreach ($line in Get-Content 'bootloader\f06_bootloader.hex') {
        if ($line -notmatch '^:[0-9A-Fa-f]+$' -or ($line.Length - 1) % 2 -ne 0) {
            throw 'HEX 文件存在非法记录'
        }
        $bytes = @()
        for ($i = 1; $i -lt $line.Length; $i += 2) {
            $bytes += [Convert]::ToInt32($line.Substring($i, 2), 16)
        }
        $count = $bytes[0]
        $address = $bytes[1] * 256 + $bytes[2]
        $type = $bytes[3]
        if ($bytes.Length -ne $count + 5 -or (($bytes | Measure-Object -Sum).Sum % 256) -ne 0) {
            throw 'HEX 文件的长度或校验和错误'
        }
        if ($type -eq 0) {
            ++$dataRecords
            if ($address + $count -gt 0x0800) {
                throw 'HEX 内容越过 0x07FF，禁止用于烧录'
            }
        } elseif ($type -ne 1 -or $count -ne 0) {
            throw 'HEX 文件包含不支持的地址扩展或记录类型'
        }
    }
    if ($dataRecords -eq 0) { throw 'HEX 文件没有代码数据' }
    Write-Host "构建通过：代码 $codeSize/2048 字节；HEX 地址均在 0x0000–0x07FF。"
    Write-Host '提示：尚未完成配置字保护和芯片实测，不可直接量产烧录。'
} finally {
    Pop-Location
}
