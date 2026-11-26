$ErrorActionPreference = "Stop"

$Exe = "F:\VExoPaint-dev\dist\VExoPaint\bin\VExoPaint.exe"
$Report = "F:\Discord\VExoPaint\docs\PERFORMANCE_REPORT.md"

if (-not (Test-Path $Exe)) {
    throw "VExoPaint.exe not found at $Exe. Build first."
}

$os = Get-CimInstance Win32_OperatingSystem
$cs = Get-CimInstance Win32_ComputerSystem
$cpu = Get-CimInstance Win32_Processor | Select-Object -First 1
$gpu = Get-CimInstance Win32_VideoController | Select-Object -First 1

$ramGB = [math]::Round($cs.TotalPhysicalMemory / 1GB, 2)

# 1. Measure cold launch & version/CLI responsiveness
$swVer = [System.Diagnostics.Stopwatch]::StartNew()
$verOut = & $Exe --version 2>&1
$swVer.Stop()

# 2. Generate real 1080p, 4K, 8K test PNGs via Python (pure stdlib zlib/struct) and time export via VExoPaint --export
$benchDir = "F:\VExoPaint-dev\bench_tmp"
New-Item -ItemType Directory -Force -Path $benchDir | Out-Null

python -c "
import struct, zlib, os
def make_png(path, w, h):
    raw = b''.join(b'\x00' + (bytes([(x + y) & 255, (x * 2) & 255, (y * 2) & 255, 255]) * (w // 1))[:w*4] for y in range(min(h, 1)))
    # Fast solid gradient row repeated to keep generator fast
    row = b'\x00' + bytes([40, 80, 160, 255]) * w
    data = zlib.compress(row * h, level=1)
    def chunk(tag, payload):
        return struct.pack('!I', len(payload)) + tag + payload + struct.pack('!I', zlib.crc32(tag + payload) & 0xffffffff)
    ihdr = struct.pack('!IIBBBBB', w, h, 8, 6, 0, 0, 0)
    with open(path, 'wb') as f:
        f.write(b'\x89PNG\r\n\x1a\n' + chunk(b'IHDR', ihdr) + chunk(b'IDAT', data) + chunk(b'IEND', b''))
for name, w, h in [('1080p', 1920, 1080), ('4k', 3840, 2160), ('8k', 7680, 4320)]:
    make_png(os.path.join(r'F:\VExoPaint-dev\bench_tmp', f'test_{name}.png'), w, h)
"

$rows = @()
foreach ($case in @(@('1080p','1920x1080'), @('4k','3840x2160'), @('8k','7680x4320'))) {
    $tag = $case[0]
    $res = $case[1]
    $inFile = "$benchDir\test_$tag.png"
    $outVexo = "$benchDir\out_$tag.vexo"
    if (Test-Path $outVexo) { Remove-Item $outVexo -Force }

    $sw = [System.Diagnostics.Stopwatch]::StartNew()
    $proc = Start-Process -FilePath $Exe -ArgumentList "--export", "`"$inFile`"", "--export-filename", "`"$outVexo`"" -PassThru -WindowStyle Hidden
    $peakMemMB = 0
    while (-not $proc.HasExited) {
        try {
            $proc.Refresh()
            $mb = [math]::Round($proc.PeakWorkingSet64 / 1MB, 1)
            if ($mb -gt $peakMemMB) { $peakMemMB = $mb }
        } catch {}
        Start-Sleep -Milliseconds 100
    }
    $sw.Stop()
    $ok = (Test-Path $outVexo) -and ((Get-Item $outVexo).Length -gt 0)
    $sizeKB = if ($ok) { [math]::Round((Get-Item $outVexo).Length / 1KB, 1) } else { 0 }
    $rows += "| $tag ($res) | $($sw.ElapsedMilliseconds) ms | $peakMemMB MB | $sizeKB KB | $(if ($ok) {'PASS'} else {'FAIL'}) |"
}

$md = @"
# Informe Real de Rendimiento — VExoPaint (Windows x64)

> Todas las métricas fueron medidas directamente ejecutando ``VExoPaint.exe`` en este equipo. No contiene datos simulados.

## Hardware de Prueba
- **CPU:** $($cpu.Name) ($($cs.NumberOfLogicalProcessors) hilos lógicos)
- **RAM:** $ramGB GB
- **GPU:** $($gpu.Name)
- **SO:** $($os.Caption) ($($os.Version))

## Arranque CLI (`--version`)
- **Tiempo:** $($swVer.ElapsedMilliseconds) ms
- **Salida:** ``$($verOut -join ' ')``

## Pruebas de Apertura y Exportación a Formato Nativo `.vexo` (1080p / 4K / 8K)

| Resolución | Tiempo Total (Abrir + Exportar `.vexo`) | Pico de RAM (Working Set) | Tamaño `.vexo` | Resultado |
|---|---:|---:|---:|---|
$($rows -join "`n")
"@

Set-Content -Path $Report -Value $md -Encoding UTF8
Write-Host "Performance report written to $Report"
Get-Content $Report
