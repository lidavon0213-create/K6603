param(
    [string]$HexPath = (Join-Path $PSScriptRoot 'ota_app_build\f06_ota_app.hex')
)

$ErrorActionPreference = 'Stop'
if (-not (Test-Path -LiteralPath $HexPath))
{
    throw "找不到应用 HEX：$HexPath"
}

$seen = New-Object 'bool[]' 6144
$image = New-Object 'byte[]' 6144
$eofSeen = $false
$countRecords = 0
$highest = -1
$lineNumber = 0
foreach ($line in Get-Content -LiteralPath $HexPath)
{
    ++$lineNumber
    if ($eofSeen -or $line -notmatch '^:[0-9A-Fa-f]+$' -or ($line.Length - 1) % 2 -ne 0)
    {
        throw "应用 HEX 格式错误：第 $lineNumber 行"
    }

    $bytes = New-Object 'System.Collections.Generic.List[int]'
    for ($i = 1; $i -lt $line.Length; $i += 2)
    {
        $bytes.Add([Convert]::ToInt32($line.Substring($i, 2), 16))
    }
    if ($bytes.Count -lt 5)
    {
        throw "应用 HEX 记录过短：第 $lineNumber 行"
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
        throw "应用 HEX 长度或校验和错误：第 $lineNumber 行"
    }

    if ($type -eq 0)
    {
        if ($length -eq 0 -or $address -lt 0x0800 -or $address + $length -gt 0x2000)
        {
            throw ('应用 HEX 第 {0} 行越过 0x0800～0x1FFF：0x{1:X4}' -f $lineNumber, $address)
        }
        for ($i = 0; $i -lt $length; ++$i)
        {
            $offset = $address + $i - 0x0800
            if ($seen[$offset])
            {
                throw ('应用 HEX 地址重复：0x{0:X4}' -f ($address + $i))
            }
            $seen[$offset] = $true
            $image[$offset] = [byte]$bytes[4 + $i]
        }
        $highest = [Math]::Max($highest, $address + $length - 1)
        ++$countRecords
    }
    elseif ($type -eq 1 -and $length -eq 0 -and $address -eq 0)
    {
        $eofSeen = $true
    }
    else
    {
        throw "应用 HEX 包含不支持的记录类型：第 $lineNumber 行"
    }
}

if (-not $eofSeen -or $countRecords -eq 0 -or -not $seen[0] -or $image[0] -ne 0x02)
{
    throw '应用 HEX 缺少结束记录、数据或 0x0800 的 LJMP 启动入口'
}
foreach ($vector in @(0x0803, 0x0813, 0x083B, 0x0843, 0x0853))
{
    $offset = $vector - 0x0800
    if (-not $seen[$offset] -or $image[$offset] -ne 0x02)
    {
        throw ('应用 HEX 缺少 0x{0:X4} 的中断向量' -f $vector)
    }
}
Write-Host ('应用 HEX 地址检查通过：0x0800～0x{0:X4}，未覆盖 Bootloader。' -f $highest)
