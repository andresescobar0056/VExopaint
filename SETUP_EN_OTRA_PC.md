# Cómo llevar VExoPaint a tu casa (para usarlo Y seguir modificándolo)

## 1. Para USARLO inmediatamente en tu casa (sin compilar nada)
Copia en una USB o sube a la nube uno de estos dos archivos de `F:\Discord\VExoPaint\release\`:
- **`VExoPaint_Portable_x64.zip` (~194 MB):** Descomprime en tu PC de casa y abre `VExoPaint\bin\VExoPaint.exe`. No necesita instalar nada.
- **`VExoPaint_Setup_x64.exe` (~123 MB):** Instalador tradicional para Windows 10/11 x64.

---

## 2. Para SEGUIR MODIFICÁNDOLO y recompilándolo en tu casa

### Opción A — La más liviana y limpia (USB de 10 MB o GitHub)
Solo necesitas llevarte la carpeta **`F:\Discord\VExoPaint`** (sin la carpeta `release/`, pesa menos de **5 MB**) o subirla a un repositorio privado en GitHub:
```powershell
cd F:\Discord\VExoPaint
git remote add origin https://github.com/TU_USUARIO/VExoPaint.git
git push -u origin main
```
En tu PC de casa:
1. Instala **Python 3.13** y **Git** (si no los tienes).
2. Copia o clona `VExoPaint` y ejecuta **un solo comando** en PowerShell (usa una ruta corta sin espacios, por ejemplo `C:\VExoPaint-dev` o `D:\VExoPaint-dev`, con al menos 25 GB libres):
```powershell
powershell -ExecutionPolicy Bypass -File .\scripts\bootstrap_home_pc.ps1 -DevRoot "C:\VExoPaint-dev" -Jobs 4
```
Ese script descarga automáticamente `CMake`, `Ninja`, `Inno Setup`, `llvm-mingw 21.1.8`, `Krita`, las dependencias precompiladas (`krita-deps`), integra tus 4 plugins + branding de VExoPaint y compila `VExoPaint.exe`.

### Opción B — Sin volver a descargar los 1.6 GB de dependencias en casa (USB de 4+ GB)
Si quieres ahorrarte la descarga en casa, copia en tu USB:
1. `F:\Discord\VExoPaint` (tu código fuente + plugins + scripts)
2. `F:\VExoPaint-dev\cache` (~1.6 GB — caché de dependencias precompiladas)
3. `F:\VExoPaint-dev\llvm-mingw-20251216-ucrt-x86_64` (~500 MB — compilador Clang 21)

En tu casa colócalos en `C:\VExoPaint-dev\` y ejecuta el mismo `bootstrap_home_pc.ps1`: reutilizará el compilador y el caché sin volver a descargarlos.

---

## 3. Cómo modificar un plugin y recompilar en 20 segundos
Cada vez que edites código en `VExoPaint\src\plugins\` (por ejemplo `VExo3DStudioDock.cpp` o `VExoComicDock.cpp`) o los temas en `assets\themes\`:
```powershell
python .\scripts\integrate_vexopaint.py --krita-dir "C:\VExoPaint-dev\krita"
cmd.exe /c "C:\VExoPaint-dev\build_all.bat"
Copy-Item "C:\VExoPaint-dev\dist\VExoPaint\bin\krita.exe" "C:\VExoPaint-dev\dist\VExoPaint\bin\VExoPaint.exe" -Force
```
`Ninja` solo recompilará los archivos que modificaste (**15–30 segundos**).
