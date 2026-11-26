param(
    [string]$DevRoot = "C:\VExoPaint-dev",
    [int]$Jobs = 4
)
$ErrorActionPreference = "Stop"
$RepoRoot = (Resolve-Path "$PSScriptRoot\..").Path

Write-Host "=== VExoPaint Home PC Bootstrap ==="
Write-Host "Repo:    $RepoRoot"
Write-Host "DevRoot: $DevRoot (use a short path with NO spaces!)"
New-Item -ItemType Directory -Force -Path $DevRoot, "$DevRoot\tools\cmake", "$DevRoot\tools\ninja" | Out-Null

# 1. Install Git, Python 3.13, CMake, Ninja, Inno Setup 6 via winget if missing
foreach ($pkg in @("Git.Git", "Kitware.CMake", "Ninja-build.Ninja", "JRSoftware.InnoSetup")) {
    winget install --id $pkg -e --accept-package-agreements --accept-source-agreements --silent | Out-Null
}

# 2. Download llvm-mingw 21.1.8 UCRT x64 (matches Krita Windows prebuilt deps)
$llvmDir = "$DevRoot\llvm-mingw-20251216-ucrt-x86_64"
if (-not (Test-Path "$llvmDir\bin\clang++.exe")) {
    $zip = "$DevRoot\llvm-mingw.zip"
    curl.exe -L --retry 3 -o $zip "https://github.com/mstorsjo/llvm-mingw/releases/download/20251216/llvm-mingw-20251216-ucrt-x86_64.zip"
    tar.exe -xf $zip -C $DevRoot
    Remove-Item $zip -Force
}

# 3. Copy CMake & Ninja to clean ASCII paths inside DevRoot\tools
$cmakePkg = Get-ChildItem "$env:LOCALAPPDATA\Microsoft\WinGet\Packages\Kitware.CMake*" -Directory | Select-Object -First 1
if ($cmakePkg) {
    $cmakeSub = Get-ChildItem $cmakePkg.FullName -Directory | Where-Object { Test-Path (Join-Path $_.FullName "bin\cmake.exe") } | Select-Object -First 1
    if ($cmakeSub -and -not (Test-Path "$DevRoot\tools\cmake\bin\cmake.exe")) {
        Copy-Item "$($cmakeSub.FullName)\*" "$DevRoot\tools\cmake\" -Recurse -Force
    }
}
$ninjaPkg = Get-ChildItem "$env:LOCALAPPDATA\Microsoft\WinGet\Packages\Ninja-build.Ninja*" -Directory | Select-Object -First 1
if ($ninjaPkg -and -not (Test-Path "$DevRoot\tools\ninja\ninja.exe")) {
    Copy-Item "$($ninjaPkg.FullName)\ninja.exe" "$DevRoot\tools\ninja\ninja.exe" -Force
}

# 4. Clone Krita & krita-deps-management
Set-Location $DevRoot
if (-not (Test-Path "krita")) { git clone --depth 1 https://invent.kde.org/graphics/krita.git krita }
if (-not (Test-Path "krita-deps-management")) { git clone --depth 1 https://invent.kde.org/packaging/krita-deps-management.git }
if (-not (Test-Path "krita-deps-management\ci-utilities")) { git clone --depth 1 https://invent.kde.org/packaging/krita-ci-utilities.git krita-deps-management\ci-utilities }

# 5. Python venv & prebuilt Krita Windows deps
if (-not (Test-Path "PythonEnv")) { python -m venv PythonEnv }
& "$DevRoot\PythonEnv\Scripts\pip.exe" install -r "$DevRoot\krita-deps-management\requirements.txt" -r "$DevRoot\krita-deps-management\ci-utilities\requirements-windows.txt"
if (-not (Test-Path "$DevRoot\_install\bin")) {
    & "$DevRoot\PythonEnv\Scripts\python.exe" "$DevRoot\krita-deps-management\tools\setup-env.py" --full-krita-env -r $DevRoot -v "$DevRoot\PythonEnv" -p "$llvmDir\bin" -p "$DevRoot\tools\cmake\bin" -p "$DevRoot\tools\ninja"
}

# 6. Integrate VExoPaint plugins & branding
python "$RepoRoot\scripts\integrate_vexopaint.py" --krita-dir "$DevRoot\krita"

# 7. Configure, Build & Install
$bat = @"
@echo off
set "PATH=$DevRoot\_install\bin;$llvmDir\bin;$DevRoot\tools\cmake\bin;$DevRoot\tools\ninja;$DevRoot\PythonEnv\Scripts;C:\Windows\System32;C:\Windows"
set "CMAKE_PREFIX_PATH=$DevRoot\_install"
set "PKG_CONFIG_PATH=$DevRoot\_install\lib\pkgconfig;$DevRoot\_install\share\pkgconfig"
set "QMAKEFEATURES=$DevRoot\_install\mkspecs/features"
set "QT_DATA_DIRS=$DevRoot\_install\share"
set "XDG_DATA_DIRS=$DevRoot\_install\share"
set "PYTHONPATH=$DevRoot\_install\lib\site-packages"
set "PYTHONHOME="
cmake -S "$DevRoot\krita" -B "$DevRoot\build" -G Ninja -DCMAKE_BUILD_TYPE=Release -DCMAKE_INSTALL_PREFIX="$DevRoot\dist\VExoPaint" -DCMAKE_PREFIX_PATH="$DevRoot\_install" -DCMAKE_C_COMPILER=clang -DCMAKE_CXX_COMPILER=clang++ -DKRITA_DEVS=OFF -DBUILD_TESTING=OFF
if errorlevel 1 exit /b 1
cmake --build "$DevRoot\build" --parallel $Jobs
if errorlevel 1 exit /b 1
cmake --install "$DevRoot\build"
"@
Set-Content -Path "$DevRoot\build_all.bat" -Value $bat -Encoding ASCII
cmd.exe /c "$DevRoot\build_all.bat"
if ($LASTEXITCODE -ne 0) { throw "Build failed" }

# 8. Deploy runtime DLLs & create VExoPaint.exe
$Dist = "$DevRoot\dist\VExoPaint"
Copy-Item "$Dist\bin\krita.exe" "$Dist\bin\VExoPaint.exe" -Force
Copy-Item "$DevRoot\_install\bin\*.dll" "$Dist\bin\" -Force -ErrorAction SilentlyContinue
Copy-Item "$llvmDir\bin\libc++.dll","$llvmDir\bin\libunwind.dll","$llvmDir\bin\libwinpthread-1.dll" "$Dist\bin\" -Force -ErrorAction SilentlyContinue
if (Test-Path "$DevRoot\_install\plugins") { Copy-Item "$DevRoot\_install\plugins\*" "$Dist\bin\" -Recurse -Force -ErrorAction SilentlyContinue }
New-Item -ItemType Directory -Force -Path "$Dist\share\vexopaint\themes","$Dist\share\vexopaint\branding" | Out-Null
Copy-Item "$RepoRoot\assets\themes\*.qss" "$Dist\share\vexopaint\themes\" -Force
Copy-Item "$RepoRoot\assets\branding\*" "$Dist\share\vexopaint\branding\" -Force
Copy-Item "$RepoRoot\LICENSES.md" "$Dist\LICENSES.md" -Force

Write-Host "=== DONE! Run $Dist\bin\VExoPaint.exe ==="
