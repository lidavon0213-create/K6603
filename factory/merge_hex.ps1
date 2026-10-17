$ErrorActionPreference = 'Stop'
$root = (Resolve-Path (Join-Path $PSScriptRoot '..')).Path
$bootHex = Join-Path $root 'bootloader\keil_build\f06_bootloader.hex'
$appHex = Join-Path $root '1_demo\Project\prj\ota_app_build\f06_ota_app.hex'
$outputRoot = Join-Path $PSScriptRoot 'factory_build'
New-Item -ItemType Directory -Path $outputRoot -Force | Out-Null
$outHex = Join-Path $outputRoot 'factory_reference.ref'
$outBin = Join-Path $outputRoot 'f06_factory_combined.bin'
$outInclude = Join-Path $outputRoot 'factory_image.inc'

function Read-ImageHex
{
    param(
        [string]$Path,
        [int]$First,
        [int]$Last,
        [byte[]]$Image,
        [bool[]]$Seen,
        [System.Collections.Generic.List[string]]$Records
    )

    if (-not (Test-Path -LiteralPath $Path))
    {
        throw "找不到 HEX 文件：$Path"
    }

    $eofSeen = $false
    $countRecords = 0
    $highest = -1
    $lineNumber = 0
    foreach ($line in Get-Content -LiteralPath $Path)
    {
        ++$lineNumber
        if ($eofSeen -or $line -notmatch '^:[0-9A-Fa-f]+$' -or ($line.Length - 1) % 2 -ne 0)
        {
            throw "HEX 格式错误：$Path 第 $lineNumber 行"
        }

        $bytes = New-Object 'System.Collections.Generic.List[int]'
        for ($i = 1; $i -lt $line.Length; $i += 2)
        {
            $bytes.Add([Convert]::ToInt32($line.Substring($i, 2), 16))
        }
        if ($bytes.Count -lt 5)
        {
            throw "HEX 记录过短：$Path 第 $lineNumber 行"
        }

        $length = $bytes[0]
        $address = $bytes[1] * 256 + $bytes[2]
        $type = $bytes[3]
        $sum = 0
        foreach ($value in $bytes)
        {
            $sum += $value
        }
        if ($bytes.Count -ne $length + 5 -or ($sum -band 0xFF) -ne 0)
        {
            throw "HEX 长度或校验和错误：$Path 第 $lineNumber 行"
        }

        if ($type -eq 0)
        {
            if ($length -eq 0 -or $address -lt $First -or $address + $length -gt $Last + 1)
            {
                throw ('HEX 数据越过允许区域 0x{0:X4}～0x{1:X4}：{2} 第 {3} 行' -f $First, $Last, $Path, $lineNumber)
            }
            for ($i = 0; $i -lt $length; ++$i)
            {
                $position = $address + $i
                if ($Seen[$position])
                {
                    throw ('HEX 地址重复：0x{0:X4}' -f $position)
                }
                $Seen[$position] = $true
                $Image[$position] = [byte]$bytes[4 + $i]
            }
            $Records.Add($line.ToUpperInvariant())
            ++$countRecords
            $highest = [Math]::Max($highest, $address + $length - 1)
        }
        elseif ($type -eq 1 -and $length -eq 0 -and $address -eq 0)
        {
            $eofSeen = $true
        }
        else
        {
            throw "HEX 包含不支持的记录类型：$Path 第 $lineNumber 行"
        }
    }

    if (-not $eofSeen -or $countRecords -eq 0)
    {
        throw "HEX 缺少数据或结束记录：$Path"
    }
    return $highest
}

# 合并失败时不保留旧产物，避免误把旧固件交给烧录器。
foreach ($output in @($outHex, $outBin))
{
    if (Test-Path -LiteralPath $output)
    {
        Remove-Item -LiteralPath $output -Force
    }
}

if (-not (Test-Path -LiteralPath $appHex))
{
    throw "应用 HEX 不存在，请先在 Keil 中构建应用工程：$appHex"
}

$image = New-Object 'byte[]' 8192
for ($i = 0; $i -lt $image.Length; ++$i)
{
    $image[$i] = 0xFF
}
$seen = New-Object 'bool[]' 8192
$records = New-Object 'System.Collections.Generic.List[string]'
$bootLast = Read-ImageHex -Path $bootHex -First 0x0000 -Last 0x07FF -Image $image -Seen $seen -Records $records
$appLast = Read-ImageHex -Path $appHex -First 0x0800 -Last 0x1FFF -Image $image -Seen $seen -Records $records

if (-not $seen[0] -or $image[0] -ne 0x02 -or
    -not $seen[0x0800] -or $image[0x0800] -ne 0x02)
{
    throw '合并失败：Bootloader 的 0x0000 或应用的 0x0800 缺少 LJMP 启动入口'
}
foreach ($vector in @(0x0803, 0x0813, 0x083B, 0x0843, 0x0853))
{
    if (-not $seen[$vector] -or $image[$vector] -ne 0x02)
    {
        throw ('合并失败：应用中断向量 0x{0:X4} 缺少 LJMP' -f $vector)
    }
}

$records.Add(':00000001FF')
[IO.File]::WriteAllBytes($outBin, $image)
[IO.File]::WriteAllLines($outHex, [string[]]$records, [Text.Encoding]::ASCII)
$assembly = New-Object 'System.Collections.Generic.List[string]'
for ($address = 0; $address -lt $image.Length;)
{
    if (-not $seen[$address])
    {
        ++$address
        continue
    }
    $assembly.Add(('CSEG AT {0:X4}H' -f $address))
    while ($address -lt $image.Length -and $seen[$address])
    {
        $values = New-Object 'System.Collections.Generic.List[string]'
        for ($i = 0; $i -lt 16 -and $address -lt $image.Length -and $seen[$address]; ++$i)
        {
            $values.Add(('0{0:X2}H' -f $image[$address]))
            ++$address
        }
        $assembly.Add('    DB ' + ($values -join ','))
    }
}
[IO.File]::WriteAllLines($outInclude, [string[]]$assembly, [Text.Encoding]::ASCII)
Write-Host ('合并通过：Bootloader 0x0000～0x{0:X4}；应用 0x0800～0x{1:X4}。' -f $bootLast, $appLast)
Write-Host "合并参考 HEX：$outHex"
Write-Host "完整 BIN：$outBin（8192 字节，空洞填 FF）"
Write-Host '注意：文件只包含主 Flash，不包含 EEPROM 0x8200 或芯片配置字。'
