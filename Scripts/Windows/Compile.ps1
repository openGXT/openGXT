param
(
    [ValidateSet('Debug', 'Release')]
    [string]$BuildType = 'Release'
)

Set-StrictMode -Version Latest
$ErrorActionPreference = 'Stop'

$compiler = 'Microsoft.VisualStudio.Component.VC.Tools.x86.x64'
$locator = "${env:ProgramFiles(x86)}\Microsoft Visual Studio\Installer\vswhere.exe"

$visualStudio = if (Test-Path $locator)
{
    & $locator -latest -products * -requires $compiler -property installationPath
}

if (-not $visualStudio)
{
    throw 'Visual Studio or Build Tools with the C++ x64 tools were not found.'
}

$batch =
@(
    "call `"$visualStudio\Common7\Tools\VsDevCmd.bat`" -arch=x64 -host_arch=x64 -no_logo"
    "cd /d `"$PSScriptRoot\..\..`""
    "cmake --workflow --preset msvc-$($BuildType.ToLower())"
)
cmd.exe /d /c ($batch -join ' && ')
exit $LASTEXITCODE