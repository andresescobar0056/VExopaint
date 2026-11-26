# Manual de Usuario — VExoPaint (Windows x64)

## 1. Descripción General
**VExoPaint** es una aplicación de escritorio nativa de 64 bits para Windows 10 y Windows 11 enfocada en ilustración digital, cómic/manga, webtoons, referencia 3D y animación 2D profesional, construida sobre el motor gráfico de código abierto Krita (GPL-3.0-or-later) con módulos nativos propios de VExoPaint.

## 2. Instalación y Modo Portable
- **Instalador (`VExoPaint_Setup_x64.exe`):** Compresión LZMA2, sin necesidad de instalar Python, Node.js ni Visual Studio. Permite seleccionar carpeta de instalación, crear acceso directo en escritorio/Menú Inicio y asociar archivos `.vexo`.
  - *Aviso de firma digital:* Si no se configuró un certificado Authenticode comercial, el instalador no está firmado digitalmente.
- **Versión Portable (`VExoPaint_Portable_x64.zip`):** Descomprime y ejecuta `VExoPaint\bin\VExoPaint.exe` directamente sin instalación.

## 3. Distribución del Espacio de Trabajo
- **Barra de menú superior:** Archivo, Editar, Vista, Imagen, Capa, Seleccionar, Filtro, Herramientas, Ventana y Ayuda.
- **Panel izquierdo:** Barra de herramientas, subherramientas y propiedades activas.
- **Lienzo central:** Pestañas de múltiples documentos, zoom/rotación/volteo acelerados por GPU/CPU.
- **Panel derecho:** Selector de color, mezclador, navegador, capas, composiciones y paneles nativos de VExoPaint:
  - **VExoPaint Tablet Diagnostics:** Inspección en tiempo real de coordenadas, presión real, inclinación X/Y, rotación, borrador y botones (Windows Ink / WinTab).
  - **VExoPaint 3D Studio:** Viewport OpenGL interactivo, maniquí y cabeza 3D, importación de modelos `.obj`, control de luz, proyección a capa y **Conversión LT (Líneas y Tramas)**.
  - **VExoPaint Manga & Webtoon:** Generador de viñetas/calles, globos de diálogo, tramas de semitono y segmentación vertical automática para Webtoon.
- **Panel inferior (desplegable):** Línea de tiempo de animación 2D ilimitada, papel cebolla, fotogramas clave y pistas de audio.

## 4. Formato Nativo `.vexo` y Formatos Compatibles
- **Nativo:** `.vexo` (conserva capas, máscaras, vectores, animación, asistentes, perfiles ICC y metadatos).
- **Importación/Exportación:** PNG, JPEG, BMP, TIFF, TGA, WebP, PSD, PSB, SVG, PDF, GIF, MP4 (requiere FFmpeg incluido), ORA, KRA, ABR, OBJ.

## 5. Tabletas Gráficas (Windows Ink y WinTab)
Accede a *Preferencias → Configuración de Tableta* para alternar entre **Windows Ink** y **WinTab** según el controlador oficial de tu dispositivo (Wacom, Huion, XP-Pen, Gaomon, Xencelabs, Surface) y verifica la señal real en el panel **VExoPaint Tablet Diagnostics**.
