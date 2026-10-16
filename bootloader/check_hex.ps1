param(
    [string]$HexPath = (Join-Path $PSScriptRoot 'keil_build\f06_bootloader.hex')
)

$ErrorActionPreference = 'Stop'
$resolvedHex = (Resolve-Path -LiteralPath $HexPath).Path
$dataRecords = 0
$minimumAddress = 0x10000
$maximumAddress = -1
$eofSeen = $false
$lineNumber = 0

foreach ($line in Get-Content -LiteralPath $resolvedHex)
{
    ++$lineNumber
    if ($eofSeen)
    {
        throw "HEX 文件第 $lineNumber 行位于结束记录之后"
    }
    if ($line -notmatch '^:[0-9A-Fa-f]+$' -or ($line.Length - 1) % 2 -ne 0)
    {
        throw "HEX 文件第 $lineNumber 行格式错误"
    }

    $bytes = @()
    for ($i = 1; $i -lt $line.Length; $i += 2)
    {
        $bytes += [Convert]::ToInt32($line.Substring($i, 2), 16)
    }
    if ($bytes.Length -lt 5)
    {
        throw "HEX 文件第 $lineNumber 行过短"
    }

    $count = $bytes[0]
    $address = $bytes[1] * 256 + $bytes[2]
    $recordType = $bytes[3]
    if ($bytes.Length -ne $count + 5 -or (($bytes | Measure-Object -Sum).Sum % 256) -ne 0)
    {
        throw "HEX 文件第 $lineNumber 行长度或校验和错误"
    }

    if ($recordType -eq 0)
    {
        if ($count -eq 0)
        {
            throw "HEX 文件第 $lineNumber 行包含空数据记录"
        }
        if ($address + $count -gt 0x0800)
        {
            throw "HEX 文件第 $lineNumber 行越过 0x07FF，禁止烧录"
        }
        ++$dataRecords
        $minimumAddress = [Math]::Min($minimumAddress, $address)
        $maximumAddress = [Math]::Max($maximumAddress, $address + $count - 1)
    }
    elseif ($recordType -eq 1 -and $count -eq 0 -and $address -eq 0)
    {
        $eofSeen = $true
    }
    else
    {
        throw "HEX 文件第 $lineNumber 行包含不支持的地址扩展或记录类型"
    }
}

if (-not $eofSeen -or $dataRecords -eq 0 -or $minimumAddress -ne 0)
{
    throw 'HEX 文件缺少结束记录、代码数据或 0x0000 入口'
}

Write-Host ('HEX 地址检查通过：0x{0:X4}～0x{1:X4}，均在 0x0000～0x07FF 内。' -f $minimumAddress, $maximumAddress)
