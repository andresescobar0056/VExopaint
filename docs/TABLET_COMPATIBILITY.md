# Informe de Compatibilidad con Tabletas Gráficas — VExoPaint

## Estado del Entorno de Pruebas
- **Sistema operativo:** Windows 10/11 x64
- **Tableta gráfica física conectada durante el desarrollo:** **Ninguna** (confirmado explícitamente por el usuario).
- **Política aplicada (Regla Absoluta §7):** No se simula presión del lápiz ni se declara compatibilidad física verificada con fabricantes sin pruebas reales en hardware.

## Arquitectura de Entrada Implementada / Planificada
1. **Capa nativa Windows Ink (`WM_POINTER` / Qt Tablet):** Integrada mediante la capa de entrada de Krita/Qt para Windows 10/11.
2. **Capa nativa WinTab (`wintab32.dll`):** Soporte dinámico de carga de controladores WinTab oficiales instalados en Windows (Wacom, Huion, XP-Pen, Gaomon, Xencelabs).
3. **Panel de Diagnóstico en Tiempo Real (`VExoTabletDiagnostics`):** Muestra en vivo coordenadas de pantalla/lienzo, presión real (`0.0 - 1.0`), inclinación X/Y (`xTilt`, `yTilt`), rotación, proximidad, modo borrador, tipo de puntero, botones y fuente de evento (Windows Ink / WinTab / Ratón).

## Matriz de Verificación por Fabricante

| Fabricante / API | Soporte en Código | Verificación con Hardware Real | Estado |
|---|---|---|---|
| **Windows Ink (genérico)** | Integrado vía Qt/Krita | Pendiente de dispositivo físico | `bloqueado por hardware` |
| **WinTab32 (genérico)** | Integrado vía Krita WinTab | Pendiente de dispositivo físico | `bloqueado por hardware` |
| **Wacom** | Soportado vía WinTab / Windows Ink | No probado físicamente | `bloqueado por hardware` |
| **Huion** | Soportado vía WinTab / Windows Ink | No probado físicamente | `bloqueado por hardware` |
| **XP-Pen** | Soportado vía WinTab / Windows Ink | No probado físicamente | `bloqueado por hardware` |
| **Gaomon** | Soportado vía WinTab / Windows Ink | No probado físicamente | `bloqueado por hardware` |
| **Xencelabs** | Soportado vía WinTab / Windows Ink | No probado físicamente | `bloqueado por hardware` |
| **Microsoft Surface Pen** | Soportado vía Windows Ink | No probado físicamente | `bloqueado por hardware` |
| **Ratón / Puntero estándar** | Integrado | Verificable en este equipo | `pendiente de ejecución` |
