param(
    [switch]$Install,
    [switch]$BuildSync,
    [switch]$CheckOnly
)

$ErrorActionPreference = 'Stop'
if (([int][bool]$Install + [int][bool]$BuildSync + [int][bool]$CheckOnly) -ne 1)
{
    throw '必须且只能指定 Install、BuildSync 或 CheckOnly 一种模式'
}

$buildDir = Join-Path $PSScriptRoot 'factory_build'
$projectOption = Join-Path $PSScriptRoot 'CodeOption.bin'
$outputOption = Join-Path $buildDir 'CodeOption.bin'

# 来自已通过量产烧录器烧录且可正常运行的 WRT 模板。
# 五个配置字依次为 FF、BF、DF、FF、8F；校验和及芯片个体数据保持 FF，不从芯片读回文件复制。
# 其中 CFG_WORD3=FF 尚未保护 Bootloader 的 IAP 区域，后续量产前须另行验证保护配置。
$words = @(0xFF, 0xBF, 0xDF, 0xFF, 0x8F)
$expected = New-Object 'byte[]' 64
for ($i = 0; $i -lt $expected.Length; ++$i)
{
    $expected[$i] = 0xFF
}
$expected[0] = 0xAC
for ($i = 0; $i -lt $words.Count; ++$i)
{
    $position = 1 + 4 * $i
    $value = [byte]$words[$i]
    $inverse = [byte]($value -bxor 0xFF)
    $expected[$position] = $value
    $expected[$position + 1] = $inverse
    $expected[$position + 2] = $inverse
    $expected[$position + 3] = $value
}
$expected[21] = 0xED

function Test-SameBytes
{
    param([string]$Path, [byte[]]$Expected)
    if (-not (Test-Path -LiteralPath $Path -PathType Leaf))
    {
        return $false
    }
    $actual = [IO.File]::ReadAllBytes($Path)
    if ($actual.Length -ne $Expected.Length)
    {
        return $false
    }
    for ($i = 0; $i -lt $actual.Length; ++$i)
    {
        if ($actual[$i] -ne $Expected[$i])
        {
            return $false
        }
    }
    return $true
}

if ($Install)
{
    New-Item -ItemType Directory -Path $buildDir -Force | Out-Null
    if ((Test-Path -LiteralPath $projectOption -PathType Leaf) -and
        -not (Test-SameBytes -Path $projectOption -Expected $expected))
    {
        $backup = Join-Path $buildDir ('CodeOption.before_fix.{0}.bin' -f (Get-Date -Format 'yyyyMMddHHmmss'))
        Copy-Item -LiteralPath $projectOption -Destination $backup -ErrorAction Stop
        Write-Host "原 Keil 配置已备份：$backup"
    }
    [IO.File]::WriteAllBytes($projectOption, $expected)
    [IO.File]::WriteAllBytes($outputOption, $expected)
    Write-Host '出厂工程的两份 CodeOption.bin 已同步为烧录器可运行配置。'
    return
}

$projectOptions = Join-Path $PSScriptRoot 'f06_factory_combined.uvopt'
if (-not (Test-Path -LiteralPath $projectOptions -PathType Leaf))
{
    throw "找不到 Keil 下载设置：$projectOptions"
}
[xml]$settings = Get-Content -LiteralPath $projectOptions -Raw -Encoding UTF8
$driverSettings = [string]$settings.ProjectOpt.Target.TargetOption.TargetDriverDllRegistry.SetRegEntry.Name
if ($driverSettings -notmatch '(^|\s)OptionFile=CodeOption\.bin(\s|$)' -or
    $driverSettings -notmatch '(^|\s)IncludeOption=1(\s|$)' -or
    $driverSettings -notmatch '(^|\s)Erase=1(\s|$)' -or
    $driverSettings -notmatch '(^|\s)Program=1(\s|$)' -or
    $driverSettings -notmatch '(^|\s)Verify=1(\s|$)')
{
    throw 'Keil 下载设置必须选用 CodeOption.bin，并勾选配置字、擦除、编程和校验'
}

if (-not (Test-SameBytes -Path $projectOption -Expected $expected))
{
    throw "出厂工程 CodeOption.bin 与已验证配置不一致：$projectOption"
}

if ($BuildSync)
{
    New-Item -ItemType Directory -Path $buildDir -Force | Out-Null
    if (-not (Test-SameBytes -Path $outputOption -Expected $expected))
    {
        [IO.File]::WriteAllBytes($outputOption, $expected)
    }
    Write-Host 'Keil 工程目录和构建目录的配置字文件已同步。'
    return
}

if (-not (Test-SameBytes -Path $outputOption -Expected $expected))
{
    throw "构建目录 CodeOption.bin 与已验证配置不一致：$outputOption"
}
Write-Host 'Keil 配置字文件检查通过。'
