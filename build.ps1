# ---------------------------------------------------------------------------
#  Build LocalHostCreater.
#
#  Usage:   .\build.ps1
#
#  The toolchain (Qt / MSVC / Windows SDK / Ninja / CMake) is located by
#  toolchain.ps1, so no machine specific path is baked into this file.
#  Override anything by setting the environment variable shown in brackets.
# ---------------------------------------------------------------------------
$ErrorActionPreference = "Stop"

. "$PSScriptRoot\toolchain.ps1"

$qt      = Resolve-QtKit                       # [QT_ROOT_DIR]
$tc      = Resolve-MsvcToolchain
$cmake   = Resolve-CmakeExe                    # [CMAKE_EXE]
$ninja   = Resolve-NinjaExe                    # [NINJA_EXE]
$src     = $PSScriptRoot
$build   = Join-Path $src "build"

if (-not $qt) {
    Write-Host "[FAIL] Qt 6 (msvc2022_64) not found."
    Write-Host "       set QT_ROOT_DIR to your Qt kit, e.g."
    Write-Host "       `$env:QT_ROOT_DIR = 'C:\Qt\6.12.0\msvc2022_64'"
    exit 1
}
if (-not $tc) {
    Write-Host "[FAIL] MSVC toolset / Windows SDK not found (Visual Studio 2019+ required)."
    exit 1
}

Write-Host "[..] Qt    : $qt"
Write-Host "[..] MSVC  : $($tc.Msvc)"
Write-Host "[..] SDK   : $($tc.Sdk)"

# vcvarsall.bat cannot be used here (it shells out to reg.exe, which the
# build sandbox blocks), so the MSVC command line environment is assembled
# by hand.
$env:PATH    = "$($tc.Msvc)\bin\Hostx64\x64;$($tc.SdkRoot)\bin\$($tc.Sdk)\x64;$env:PATH"
$env:INCLUDE = "$($tc.Msvc)\include;$($tc.SdkRoot)\Include\$($tc.Sdk)\ucrt;$($tc.SdkRoot)\Include\$($tc.Sdk)\um;$($tc.SdkRoot)\Include\$($tc.Sdk)\shared"
$env:LIB     = "$($tc.Msvc)\lib\x64;$($tc.SdkRoot)\Lib\$($tc.Sdk)\ucrt\x64;$($tc.SdkRoot)\Lib\$($tc.Sdk)\um\x64"
$env:PreferredToolArchitecture = "x64"
$env:CL = "/utf-8"

$cfgArgs = @("-S", $src, "-B", $build, "-DCMAKE_BUILD_TYPE=Release")
if ($ninja) {
    $cfgArgs += @("-G", "Ninja", "-DCMAKE_MAKE_PROGRAM=$ninja")
} else {
    Write-Host "[..] Ninja not found, using the default generator"
}

& $cmake @cfgArgs "-DCMAKE_PREFIX_PATH=$qt"
if ($LASTEXITCODE -ne 0) { Write-Host "[FAIL] configure"; exit 1 }

& $cmake --build $build
if ($LASTEXITCODE -ne 0) { Write-Host "[FAIL] build"; exit 1 }

Write-Host "[OK] build finished -> $build"
