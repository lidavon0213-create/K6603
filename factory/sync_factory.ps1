param(
    [Parameter(Mandatory = $true)]
    [ValidateSet('Bootloader', 'App')]
    [string]$Source,
    [string]$KeilUv4 = 'D:\Keil_v5\UV4\UV4.exe'
)

$ErrorActionPreference = 'Stop'
$root = (Resolve-Path (Join-Path $PSScriptRoot '..')).Path
$factoryProject = Join-Path $PSScriptRoot 'f06_factory_combined.uvproj'
$factoryHex = Join-Path $PSScriptRoot 'factory_build\f06_factory_combined.hex'
$log = Join-Path $PSScriptRoot 'factory_build\factory_sync.log'

if ($Source -eq 'Bootloader')
{
    & (Join-Path $root 'bootloader\check_hex.ps1')
}
else
{
    & (Join-Path $root '1_demo\Project\prj\check_app_hex.ps1')
}

if ($env:F06_FACTORY_BUILDING -eq '1')
{
    Write-Host '出厂工程正在增量构建，稍后统一合并；跳过嵌套同步。'
    return
}

if (-not (Test-Path -LiteralPath $KeilUv4))
{
    throw "找不到 Keil µVision：$KeilUv4"
}

# 子工程构建完成后，出厂工程只合并当前 HEX；不再重新编译 Boot 或应用。
$previousReady = $env:F06_FACTORY_CHILD_HEX_READY
$env:F06_FACTORY_CHILD_HEX_READY = '1'
try
{
    $process = Start-Process -FilePath $KeilUv4 -ArgumentList @(
        '-r', ('"' + $factoryProject + '"'), '-o', ('"' + $log + '"')) `
        -WindowStyle Hidden -Wait -PassThru
    if ($process.ExitCode -ne 0)
    {
        throw "出厂工程同步失败：Keil 退出码 $($process.ExitCode)，请查看 $log"
    }
}
finally
{
    $env:F06_FACTORY_CHILD_HEX_READY = $previousReady
}

if (-not (Test-Path -LiteralPath $factoryHex))
{
    throw "出厂工程同步失败：未生成 $factoryHex"
}
Write-Host "出厂 HEX 已同步：$factoryHex"
