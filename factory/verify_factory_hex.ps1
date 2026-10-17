$ErrorActionPreference = 'Stop'
$buildDir = Join-Path $PSScriptRoot 'factory_build'
$finalHex = Join-Path $buildDir 'f06_factory_combined.hex'
$referenceHex = Join-Path $buildDir 'factory_reference.ref'
$passed = $false

function Read-HexImage
{
    param([string]$Path)

    if (-not (Test-Path -LiteralPath $Path))
    {
        throw "HEX 文件不存在：$Path"
    }
    $image = New-Object 'byte[]' 8192
    $seen = New-Object 'bool[]' 8192
    $eofSeen = $false
    $byteCount = 0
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
            if ($length -eq 0 -or $address + $length -gt 0x2000)
            {
                throw "HEX 地址超出主 Flash：$Path 第 $lineNumber 行"
            }
            for ($i = 0; $i -lt $length; ++$i)
            {
                $position = $address + $i
                if ($seen[$position])
                {
                    throw ('HEX 地址重复：0x{0:X4}' -f $position)
                }
                $seen[$position] = $true
                $image[$position] = [byte]$bytes[4 + $i]
                ++$byteCount
            }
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
    if (-not $eofSeen -or $byteCount -eq 0)
    {
        throw "HEX 缺少结束记录或代码数据：$Path"
    }
    return @{ Image = $image; Seen = $seen; ByteCount = $byteCount }
}

try
{
    $expected = Read-HexImage -Path $referenceHex
    $actual = Read-HexImage -Path $finalHex
    if ($actual.ByteCount -ne $expected.ByteCount)
    {
        throw "出厂 HEX 数据量不一致：期望 $($expected.ByteCount)，实际 $($actual.ByteCount)"
    }
    for ($address = 0; $address -lt 8192; ++$address)
    {
        if ($actual.Seen[$address] -ne $expected.Seen[$address] -or
            ($expected.Seen[$address] -and $actual.Image[$address] -ne $expected.Image[$address]))
        {
            throw ('出厂 HEX 与 Bootloader/应用原始数据不一致：0x{0:X4}' -f $address)
        }
    }
    if (-not $actual.Seen[0] -or $actual.Image[0] -ne 0x02 -or
        -not $actual.Seen[0x0800] -or $actual.Image[0x0800] -ne 0x02)
    {
        throw '出厂 HEX 缺少 Bootloader 或应用 LJMP 启动入口'
    }
    & (Join-Path $PSScriptRoot 'prepare_code_option.ps1') -CheckOnly
    $passed = $true
    Write-Host "出厂 HEX 校验通过：$($actual.ByteCount) 字节与两个 Keil 工程的当前构建完全一致，可供 F8 下载。"
}
finally
{
    if (-not $passed -and (Test-Path -LiteralPath $finalHex))
    {
        Remove-Item -LiteralPath $finalHex -Force
    }
}
