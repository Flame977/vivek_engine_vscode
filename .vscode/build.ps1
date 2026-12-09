param(
    [ValidateSet("Debug", "Release")]
    [string]$Configuration = "Debug",

    [ValidateSet("Build", "Rebuild", "Clean")]
    [string]$Target = "Build"
)

$ErrorActionPreference = "Stop"
$project = Join-Path $PSScriptRoot "..\Vivek_Engine.vcxproj"

$vswhere = Join-Path ${env:ProgramFiles(x86)} "Microsoft Visual Studio\Installer\vswhere.exe"
if (Test-Path $vswhere) {
    $vsInstall = & $vswhere -latest -products "*" -requires Microsoft.Component.MSBuild -property installationPath
}

$msbuild = if ($vsInstall) {
    Join-Path $vsInstall "MSBuild\Current\Bin\MSBuild.exe"
} else {
    (Get-Command msbuild.exe -ErrorAction SilentlyContinue).Source
}

if (-not $msbuild -or -not (Test-Path $msbuild)) {
    throw "MSBuild was not found. Install Visual Studio 2022 with the Desktop development with C++ workload."
}

& $msbuild $project "/t:$Target" "/p:Configuration=$Configuration" "/p:Platform=x64" "/m" "/nologo"
if ($LASTEXITCODE -ne 0) {
    exit $LASTEXITCODE
}
