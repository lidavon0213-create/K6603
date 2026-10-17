param([string]$KeilUv4 = 'D:\Keil_v5\UV4\UV4.exe')

$ErrorActionPreference = 'Stop'
$root = (Resolve-Path (Join-Path $PSScriptRoot '..')).Path
$buildDir = Join-Path $PSScriptRoot 'factory_build'
$bootProject = Join-Path $root 'bootloader\f06_bootloader.uvproj'
$appProject = Join-Path $root '1_demo\Project\prj\test_uart.uvproj'
$bootHex = Join-Path $root 'bootloader\keil_build\f06_bootloader.hex'
$appHex = Join-Path $root '1_demo\Project\prj\ota_app_build\f06_ota_app.hex'
$mergeScript = Join-Path $PSScriptRoot 'merge_hex.ps1'
$prepareOptionScript = Join-Path $PSScriptRoot 'prepare_code_option.ps1'
$combinedHex = Join-Path $buildDir 'f06_factory_combined.hex'
$combinedBin = Join-Path $buildDir 'f06_factory_combined.bin'
$referenceHex = Join-Path $buildDir 'factory_reference.ref'
$imageInclude = Join-Path $buildDir 'factory_image.inc'

New-Item -ItemType Directory -Path $buildDir -Force | Out-Null

# 构建开始前移除旧合并产物；前两项工程任一失败时，目录中不会留下旧固件。
foreach ($output in @($combinedHex, $combinedBin, $referenceHex, $imageInclude))
{
    if (Test-Path -LiteralPath $output)
    {
        Remove-Item -LiteralPath $output -Force
    }
}
if (-not (Test-Path -LiteralPath $KeilUv4))
{
    throw "找不到 Keil µVision：$KeilUv4"
}
& $prepareOptionScript -BuildSync

function Invoke-KeilProject
{
    param(
        [string]$Name,
        [string]$Project,
        [string]$Hex,
        [string]$Log,
        [switch]$RequireAddressCheck
    )

    $started = (Get-Date).ToUniversalTime()
    $process = Start-Process -FilePath $KeilUv4 -ArgumentList @(
        '-r', ('"' + $Project + '"'), '-o', ('"' + $Log + '"')) `
        -WindowStyle Hidden -Wait -PassThru
    if ($process.ExitCode -ne 0)
    {
        throw "$Name 构建失败：Keil 退出码 $($process.ExitCode)"
    }
    if (-not (Test-Path -LiteralPath $Log))
    {
        throw "$Name 构建失败：未生成构建日志"
    }

    $logText = Get-Content -LiteralPath $Log -Raw -Encoding Default
    if ($logText -notmatch '0 Error\(s\), 0 Warning\(s\)')
    {
        throw "$Name 构建出现错误或警告，请查看：$Log"
    }
    if ($RequireAddressCheck -and $logText -notmatch 'HEX 地址检查通过')
    {
        throw "$Name 未通过独立地址检查，请查看：$Log"
    }
    if (-not (Test-Path -LiteralPath $Hex))
    {
        throw "$Name 构建失败：未生成 HEX：$Hex"
    }
    if ((Get-Item -LiteralPath $Hex).LastWriteTimeUtc -lt $started.AddSeconds(-2))
    {
        throw "$Name 构建失败：HEX 未更新，禁止使用旧文件"
    }
    Write-Host "$Name 已由当前 Keil 工程重新构建。"
}

Invoke-KeilProject -Name 'Bootloader' -Project $bootProject -Hex $bootHex `
    -Log (Join-Path $buildDir 'bootloader_build.log') -RequireAddressCheck
Invoke-KeilProject -Name '应用层' -Project $appProject -Hex $appHex `
    -Log (Join-Path $buildDir 'app_build.log') -RequireAddressCheck

& $mergeScript
if (-not (Test-Path -LiteralPath $referenceHex) -or
    -not (Test-Path -LiteralPath $combinedBin) -or
    -not (Test-Path -LiteralPath $imageInclude))
{
    throw '合并脚本未生成汇编输入、参考 HEX 或完整 BIN'
}
Write-Host '汇编输入已准备好，Keil 将据此生成可直接下载的合并 HEX。'
