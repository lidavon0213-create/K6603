param([string]$KeilBin = 'D:\Keil_v5\C51\BIN')

$ErrorActionPreference = 'Stop'
$root = (Resolve-Path (Join-Path $PSScriptRoot '..\..\..')).Path
$buildDir = Join-Path $PSScriptRoot 'ota_app_build'
New-Item -ItemType Directory -Path $buildDir -Force | Out-Null

function Invoke-Keil {
    param([string]$Tool, [string[]]$Arguments)
    $output = & (Join-Path $KeilBin $Tool) @Arguments 2>&1
    $output | ForEach-Object { Write-Host $_ }
    if ($LASTEXITCODE -ne 0) { throw "$Tool 执行失败，退出码 $LASTEXITCODE" }
    return ($output -join "`n")
}

Push-Location $root
try {
    $sources = @(
        'Library\Source\lib_uart0.c', 'user_com\user_com.c',
        '1_demo\Project\src\main.c', '1_demo\Project\src\int.c',
        '1_demo\Project\src\data.c', '1_demo\Project\src\Init.c',
        '1_demo\Project\src\key.c', '1_demo\Project\src\time.c',
        '1_demo\Project\src\YG_adc_num.c', 'Library\Source\lib_adc.c',
        '1_demo\Project\src\sleep_game.c',
        '1_demo\Project\src\conmonct_light.c',
        '1_demo\Project\src\Key_New.c', '1_demo\Project\src\Sleep_New.c',
        '1_demo\Project\src\uart_rx.c',
        '1_demo\Project\src\app_ota.c',
        '1_demo\Project\src\app_ota_protocol.c'
    )
    $objects = @()
    foreach ($source in $sources) {
        $name = [IO.Path]::GetFileNameWithoutExtension($source)
        $object = Join-Path $buildDir "$name.obj"
        Invoke-Keil 'C51.EXE' @($source,
            'INCDIR(2_CMSIS,Library\Include,user_com,1_demo\Project\src)',
            "OBJECT($object)", "PRINT($buildDir\$name.lst)",
            'OPTIMIZE(9,SIZE)', 'INTVECTOR(0x800)') | Out-Null
        $objects += $object
    }
    $startup = Join-Path $buildDir 'startup_app_0800.obj'
    Invoke-Keil 'A51.EXE' @('StartUp\STARTUP_F06_APP_0800.A51',
        "OBJECT($startup)", "PRINT($buildDir\startup_app_0800.lst)") | Out-Null
    $objects = @($startup) + $objects
    $base = Join-Path $buildDir 'f06_ota_app'
    $link = Invoke-Keil 'LX51.EXE' @(($objects -join ','), "TO $base",
        'CLASSES(CODE(C:0800H-C:1FFFH),CONST(C:0800H-C:1FFFH),XDATA(X:0000H-X:00FFH))',
        'REMOVEUNUSED')
    if ($link -notmatch 'Program Size:.*code=(\d+)') {
        throw '无法读取应用程序体积'
    }
    $size = [int]$Matches[1]
    if ($size -gt 6144) { throw "应用代码 $size 字节，超过 6 KB 应用区" }
    Invoke-Keil 'OHX51.EXE' @($base, "HEXFILE($base.hex)") | Out-Null

    $image = New-Object 'byte[]' 6144
    for ($i = 0; $i -lt $image.Length; ++$i) { $image[$i] = 0xFF }
    $seen = New-Object 'bool[]' 6144
    $highest = -1
    foreach ($line in Get-Content "$base.hex") {
        if ($line -notmatch '^:[0-9A-Fa-f]+$' -or ($line.Length - 1) % 2 -ne 0) {
            throw '应用 HEX 包含非法记录'
        }
        $bytes = @()
        for ($i = 1; $i -lt $line.Length; $i += 2) {
            $bytes += [Convert]::ToInt32($line.Substring($i, 2), 16)
        }
        $count = $bytes[0]
        $address = $bytes[1] * 256 + $bytes[2]
        $type = $bytes[3]
        if ($bytes.Length -ne $count + 5 -or (($bytes | Measure-Object -Sum).Sum % 256) -ne 0) {
            throw '应用 HEX 的长度或校验和错误'
        }
        if ($type -eq 0) {
            if ($address -lt 0x0800 -or $address + $count -gt 0x2000) {
                throw '应用 HEX 写入范围越过 0x0800–0x1FFF'
            }
            for ($i = 0; $i -lt $count; ++$i) {
                $offset = $address + $i - 0x0800
                if ($seen[$offset]) { throw '应用 HEX 存在重复地址' }
                $image[$offset] = [byte]$bytes[4 + $i]
                $seen[$offset] = $true
                if ($offset -gt $highest) { $highest = $offset }
            }
        } elseif ($type -ne 1 -or $count -ne 0) {
            throw '应用 HEX 包含不支持的扩展地址记录'
        }
    }
    if ($highest -lt 0 -or -not $seen[0] -or $image[0] -ne 0x02) {
        throw '应用缺少 0x0800 的 LJMP 启动入口'
    }
    foreach ($vector in @(3, 0x13, 0x3B, 0x43, 0x53)) {
        if (-not $seen[$vector] -or $image[$vector] -ne 0x02) {
            throw ("应用缺少 0x{0:X4} 的中断向量" -f (0x0800 + $vector))
        }
    }
    $length = $highest + 1
    $bin = New-Object 'byte[]' $length
    [Array]::Copy($image, $bin, $length)
    [IO.File]::WriteAllBytes("$base.bin", $bin)
    [int]$sum16 = 0
    foreach ($value in $bin) {
        $sum16 = ($sum16 + [int]$value) -band 0xFFFF
    }
    Write-Host ("应用构建通过：代码 {0}/6144 字节；BIN 长度 {1} 字节；16 位累加和 0x{2:X4}" -f $size, $length, $sum16)
    Write-Host 'BIN 从 0x0800 开始；请勿把原始 HEX 当作完整芯片镜像烧录。'
} finally {
    Pop-Location
}
