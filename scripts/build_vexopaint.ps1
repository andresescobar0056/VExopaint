$ErrorActionPreference = "Stop"

$DevRoot = "F:\VExoPaint-dev"
$KritaSrc = "$DevRoot\krita"
$BuildDir = "$DevRoot\build"
$DistDir = "$DevRoot\dist\VExoPaint"
$ReleaseDir = "F:\Discord\VExoPaint\release"

Write-Host "=== 1. Integrating VExoPaint native C++ plugins ==="
python F:\Discord\VExoPaint\scripts\integrate_vexopaint.py

New-Item -ItemType Directory -Force -Path $BuildDir, $DistDir, $ReleaseDir | Out-Null

# Write a clean cmd wrapper that activates Krita's env.bat and runs CMake + Ninja
$buildCmd = @"
@echo off
call "$DevRoot\env.bat"
set CMAKE_GENERATOR=Ninja
cmake -S "$KritaSrc" -B "$BuildDir" ^
  -G Ninja ^
  -DCMAKE_BUILD_TYPE=Release ^
  -DCMAKE_INSTALL_PREFIX="$DistDir" ^
  -DCMAKE_C_COMPILER=clang ^
  -DCMAKE_CXX_COMPILER=clang++ ^
  -DKRITA_DEVS=OFF ^
  -DBUILD_TESTING=OFF ^
  -DFETCH_TRANSLATIONS=OFF
if errorlevel 1 exit /b 1
cmake --build "$BuildDir" --parallel 4
if errorlevel 1 exit /b 1
cmake --install "$BuildDir"
if errorlevel 1 exit /b 1
"@

$cmdFile = "$DevRoot\run_build.bat"
Set-Content -Path $cmdFile -Value $buildCmd -Encoding ASCII

Write-Host "=== 2. Configuring & Building VExoPaint (Release x64, -j 4) ==="
cmd.exe /c $cmdFile
if ($LASTEXITCODE -ne 0) {
    throw "Build failed with exit code $LASTEXITCODE"
}

Write-Host "=== 3. Copying runtime DLLs and creating VExoPaint.exe ==="
if (Test-Path "$DistDir\bin\krita.exe") {
    Copy-Item "$DistDir\bin\krita.exe" "$DistDir\bin\VExoPaint.exe" -Force
}
if (Test-Path "$DevRoot\_install\bin") {
    Copy-Item "$DevRoot\_install\bin\*.dll" "$DistDir\bin\" -Force -ErrorAction SilentlyContinue
}
Copy-Item "F:\Discord\VExoPaint\assets\themes\*.qss" "$DistDir\share\vexopaint\themes\" -Force -ErrorAction SilentlyContinue
Copy-Item "F:\Discord\VExoPaint\LICENSES.md" "$DistDir\LICENSES.md" -Force

Write-Host "=== 4. Building Portable ZIP ==="
$portableZip = "$ReleaseDir\VExoPaint_Portable_x64.zip"
if (Test-Path $portableZip) { Remove-Item $portableZip -Force }
tar.exe -a -c -f $portableZip -C "$DevRoot\dist" VExoPaint

Write-Host "=== 5. Building Inno Setup Installer (LZMA2) ==="
$iscc = "$env:LOCALAPPDATA\Programs\Inno Setup 6\ISCC.exe"
if (Test-Path $iscc) {
    & $iscc "F:\Discord\VExoPaint\packaging\VExoPaint_Setup_x64.iss"
} else {
    Write-Warning "ISCC.exe not found at $iscc"
}
Write-Host "=== VExoPaint Build & Packaging Complete ==="
