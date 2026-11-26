# VExoPaint — Plan Técnico y Arquitectura

## 1. Decisiones Arquitectónicas Aprobadas
- **Base del motor gráfico:** Krita (`https://invent.kde.org/graphics/krita`, rama `master`, licencia **GPL v3.0-or-later**).
- **Licencia del proyecto VExoPaint:** **GPL v3.0-or-later** (compatible con Krita, KDE Frameworks, Qt, FFmpeg y Assimp/BSD).
- **Toolchain Windows x64:** `llvm-mingw` (LLVM 21.1.8 UCRT x86_64) + `CMake` + `Ninja` + `krita-deps-management` (dependencias precompiladas oficiales de KDE `teams/ci-artifacts/krita-windows`) + `Inno Setup 6` + `7-Zip`.
- **Ubicación de compilación pesada:** `F:\VExoPaint-dev\` (47.11 GB libres) para evitar saturar `C:` (16.38 GB libres).
- **Repositorio de código propio y documentación:** `F:\Discord\VExoPaint\` (Git `main`).

## 2. Sistema de Diseño UI/UX (VExoPaint — `ui-ux-pro-max`)
- **Arquetipo:** *Dark Mode Native* profesional para producción artística (con tema claro opcional).
- **Tokens de color (Dark Mode):**
  - Canvas surround: `#1A1B1E`
  - Base / Surface 0: `#222428`
  - Panel / Surface 1: `#2B2E33`
  - Hover / Active / Surface 2: `#363A42`
  - Primary Accent (VExo Cyan-Indigo): `#4C8BF5`
  - Selection / Focus Ring: `#6EA8FE`
  - Text Primary: `#ECEEF2` (contraste > 10:1)
  - Text Secondary: `#A0A6B2` (contraste > 4.5:1)
  - Semantic: Success `#38B26E`, Warning `#E5A93B`, Danger `#E05252`.
- **Distribución por defecto (estilo CSP):**
  - Izquierda extrema: Barra de herramientas vertical (iconos SVG propios, sin emojis).
  - Izquierda interior: Subherramientas y propiedades de herramienta.
  - Centro: Lienzo con pestañas de múltiples documentos.
  - Derecha: Rueda de color / Mezclador, Navegador, Capas y Biblioteca de materiales.
  - Inferior (desplegable): Línea de tiempo de animación 2D.
  - Barra de estado: Zoom, memoria RAM usada, perfil de color, coordenadas y estado de tableta.

## 3. Componentes Reutilizados de Krita vs Módulos Propios de VExoPaint
| Dominio | Base Krita Reutilizada | Extensiones / Módulos Propios VExoPaint |
|---|---|---|
| Motor de dibujo | KisPaintOp, pinceles raster/pigmento/acuarela/óleo/ABR, estabilizador, subpíxel, multihilo | Presets originales VExoPaint, identidad y perfiles CSP-like |
| Sistema de capas | Raster, vector (SVG/Flake), ajuste, relleno, máscaras, grupos, fusión, alfa | Composiciones de capas, capas 3D, capas de viñeta/globo |
| Tabletas | WinTab + Windows Ink nativos de Krita | **Panel de diagnóstico en tiempo real** (presión, inclinación, rotación, eventos) + perfiles por dispositivo |
| Formato de archivo | KRA, ORA, PSD, PNG, JPEG, TIFF, WebP, SVG, PDF, GIF, MP4 | **Formato nativo `.vexo`** (contenedor ZIP extendido con metadatos VExoPaint, escenas 3D y multipágina) |
| Sistema 3D | *(no nativo en Krita)* | **Módulo `vexopaint-3d`** (OpenGL + visor/importador OBJ/GLTF/GLB, cámara, iluminación, proyección a capa/líneas) |
| Manga / Webtoon | Asistentes de perspectiva, simetría, vector | **Módulo `vexopaint-comic`** (viñetas, globos, tramas, multipágina, vista móvil y corte webtoon) |
| Animación 2D | Timeline ilimitada, papel cebolla, audio, FFmpeg MP4/GIF/PNG | Integración directa con workspace VExoPaint |
| Empaquetado | Deploy DLLs Windows | **Inno Setup 6 (`VExoPaint_Setup_x64.exe`)** + **`VExoPaint_Portable_x64.zip`** |

## 4. Hitos Verificables
1. **Hito 1 — Entorno, Paridad y Plan:** Toolchain instalado, `FEATURE_PARITY.md` (266 entradas), repositorio Git con checkpoints.
2. **Hito 2 — Compilación Base de Krita/VExoPaint:** Dependencias `krita-deps` descargadas, compilación Release x64 funcional y ejecutable verificada.
3. **Hito 3 — Identidad VExoPaint & `.vexo`:** Branding propio (logo, icono, splash, temas QSS, workspace estilo CSP) y soporte `.vexo`.
4. **Hito 4 — Módulos Propios:** Panel de diagnóstico de tableta en tiempo real, módulo 3D, herramientas de manga/webtoon, pruebas automatizadas.
5. **Hito 5 — Rendimiento, Empaquetado y Entrega:** Benchmarks reales (1080p/4K/8K), `VExoPaint_Setup_x64.exe` (LZMA2), `VExoPaint_Portable_x64.zip`, manuales, licencias y actualización de `FEATURE_PARITY.md`.
