# Licencias y Atribuciones de Terceros — VExoPaint

VExoPaint se distribuye bajo la licencia **GNU General Public License v3.0 o posterior (GPL-3.0-or-later)**, en cumplimiento con las obligaciones de copyleft del motor base de Krita y sus dependencias.

## Componentes y Licencias Verificadas

| Componente | Uso en VExoPaint | Licencia | Compatibilidad con GPL-3.0 | Fuente Oficial |
|---|---|---|---|---|
| **Krita** | Motor gráfico base (renderizado raster/vector, capas, pinceles, animación, gestión de color, I/O) | GPL-3.0-or-later | Compatible (licencia base del proyecto) | https://invent.kde.org/graphics/krita |
| **Qt (5/6)** | Framework de interfaz gráfica, ventanas, OpenGL, eventos de tableta | LGPL-3.0 / GPL-3.0 | Compatible | https://www.qt.io/ |
| **KDE Frameworks** (`kconfig`, `karchive`, `kwidgetsaddons`, `ki18n`, etc.) | Utilidades de configuración, internacionalización y widgets | LGPL-2.1-or-later / MIT / BSD | Compatible | https://invent.kde.org/frameworks |
| **LittleCMS 2 (lcms2)** | Gestión de color RGB, CMYK, Lab y perfiles ICC | MIT | Compatible | https://www.littlecms.com/ |
| **FFmpeg** | Exportación/importación de video MP4 y secuencias animadas | LGPL-2.1+ / GPL-2.0+ | Compatible | https://ffmpeg.org/ |
| **OpenEXR / Imath** | Imágenes HDR y precisión float16 | BSD-3-Clause | Compatible | https://openexr.com/ |
| **libpng / libjpeg-turbo / libtiff / libwebp / giflib** | Formatos estándar de imagen | zlib / IJG / BSD / MIT | Compatible | Repositorios oficiales / `krita-deps` |
| **QuaZip** | Contenedor ZIP para `.vexo`, `.kra`, `.ora` | LGPL-2.1 | Compatible | https://github.com/stachenov/quazip |
| **Eigen3 / xsimd / Highway** | Álgebra lineal y vectorización SIMD | MPL-2.0 / BSD-3-Clause / Apache-2.0 | Compatible | Repositorios oficiales |
| **Assimp** *(planificado para módulo 3D)* | Importación de modelos 3D (OBJ, FBX, GLTF, GLB) | BSD-3-Clause | Compatible | https://github.com/assimp/assimp |
| **Inno Setup 6** | Empaquetado del instalador Windows x64 | Inno Setup License (permisiva, libre redistribución) | Compatible (herramienta de empaquetado) | https://jrsoftware.org/isinfo.php |
| **llvm-mingw** | Compilador C/C++ Clang/LLD para Windows x64 UCRT | Apache-2.0 WITH LLVM-exception / ISC | Compatible (toolchain) | https://github.com/mstorsjo/llvm-mingw |

## Regla de Propiedad Intelectual
- VExoPaint **NO** contiene código fuente, binarios, recursos gráficos, pinceles propietarios ni servicios privados de Clip Studio Paint / CELSYS.
- Todos los logotipos, iconos SVG, pantalla de inicio, temas QSS y preajustes propios de VExoPaint son originales.
