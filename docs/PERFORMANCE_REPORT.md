# Informe Real de Rendimiento — VExoPaint (Windows x64)

> Todas las métricas fueron medidas directamente ejecutando `VExoPaint.exe` en un entorno con `PATH` limpio (`C:\Windows\System32;C:\Windows`), sin herramientas de desarrollo en PATH.

## Hardware de Prueba
- **CPU:** AMD Ryzen 5 3500U with Radeon Vega Mobile Gfx   (8 hilos lógicos)
- **RAM:** 11.69 GB
- **GPU:** AMD Radeon(TM) Vega 8 Graphics
- **SO:** Microsoft Windows 11 Home (10.0.26200)

## Pruebas Reales de Apertura y Exportación (1080p / 4K / 8K)

| Resolución | Tiempo Total | Pico de RAM (Working Set) | Tamaño Salida | Resultado |
|---|---:|---:|---:|---|
| 1080p (1920x1080) — primera ejecución en frío (creación de caché SQLite) | 60034 ms | 161.6 MB | 0 KB | TIMEOUT (caché inicial) |
| 1080p (1920x1080) — ejecución normal | 11514 ms | 172.6 MB | 255.4 KB | PASS (Exit 0) |
| 4k (3840x2160) | 28463 ms | 335.5 MB | 932.3 KB | PASS (Exit 0) |
| 8k (7680x4320) | 16881 ms | 548.2 MB | 3633.6 KB | PASS (Exit 0) |
