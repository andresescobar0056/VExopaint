# Registro de Cambios (Changelog) — VExoPaint

## [1.0.0-alpha.1] - 2026-11-26
### Añadido
- Análisis completo de la lista oficial de funciones de Clip Studio Paint EX (`FEATURE_PARITY.md` con 266 entradas).
- Identidad visual original de VExoPaint (`vexopaint_logo.svg`, `vexopaint_splash.svg`, temas oscuro y claro QSS).
- Plugin nativo C++ `vexotabletdiag`: panel de diagnóstico en tiempo real para Windows Ink / WinTab sin simulación de presión.
- Plugin nativo C++ `vexo3dstudio`: viewport OpenGL 3D, maniquí/cabeza procedural, importación `.obj`, iluminación direccional, proyección a capa y extracción LT (Sobel + tramas).
- Plugin nativo C++ `vexocomic`: generador de viñetas con calles configurables, globos de diálogo, tramas 60-LPI y segmentación automática vertical para Webtoon.
- Plugin nativo C++ `vexoformat`: importación y exportación del formato nativo `.vexo`.
- Scripts reproducibles de compilación (`CMake` + `Ninja` + `Clang 21.1.8 UCRT x64`) y empaquetado (`VExoPaint_Setup_x64.iss` con Inno Setup 6 LZMA2 y versión portable `.zip`).
- Auditoría de licencias (`LICENSES.md`) y matriz de compatibilidad con tabletas (`docs/TABLET_COMPATIBILITY.md`).
