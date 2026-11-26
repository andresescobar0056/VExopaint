import json
from pathlib import Path

src = Path(r"F:\VExoPaint-dev\csp_functions.json")
items = json.loads(src.read_text(encoding="utf-8"))

cat_map = {
    "Palettes": ("UI", "vexopaint-ui / krita-dockers"),
    "Tools": ("TOOL", "vexopaint-tools / krita-tools"),
    "Layers": ("LAY", "vexopaint-layers / krita-image"),
    "Brush": ("BRU", "vexopaint-brushes / krita-paintops"),
    "Window & Display Features": ("WIN", "vexopaint-ui / krita-canvas"),
    "Edit": ("EDT", "vexopaint-edit / krita-image"),
    "Layer": ("LYR", "vexopaint-layers / krita-image"),
    "Vector": ("VEC", "vexopaint-vector / krita-flake"),
    "Filter": ("FLT", "vexopaint-filters / krita-filters"),
    "Text": ("TXT", "vexopaint-text / krita-flake-text"),
    "Creation Support Features": ("SUP", "vexopaint-3d-assist / krita-assistants"),
    "Manage multi-page works": ("MPG", "vexopaint-comic / multipage-manager"),
    "Animated illustrations and animations *7": ("ANI", "vexopaint-animation / krita-timeline"),
    "Other": ("OTH", "vexopaint-io-core / krita-impex"),
}

extras = [
    ("VEXO-FMT-001", "**Formato nativo `.vexo`**", "Contenedor ZIP/KRA extendido que preserva capas, máscaras, pinceles, vectores, animación, escenas 3D, materiales, ICC y metadatos.", "vexopaint-io", "QuaZip, Krita Store", "pendiente"),
    ("VEXO-TAB-001", "**Panel de diagnóstico de tableta en tiempo real**", "Muestra coordenadas, presión real, inclinación X/Y, rotación, proximidad, borrador y botones en vivo (Windows Ink + WinTab).", "vexopaint-tablet", "WinTab32, Windows Ink, Qt", "pendiente"),
    ("VEXO-TAB-002", "**Verificación física con tableta gráfica (Wacom/Huion/XP-Pen/Surface)**", "Pruebas con lápiz físico de presión, inclinación, borrador y rechazo de palma.", "vexopaint-tablet", "Hardware físico de tableta", "bloqueada"),
    ("VEXO-UI-001", "**Identidad visual VExoPaint (tema oscuro/claro, logo, splash, iconos propios)**", "UI estilo CSP con recursos 100% originales, sin emojis, soporte DPI y multimonitor.", "vexopaint-ui", "Qt Widgets, SVG", "pendiente"),
    ("VEXO-PKG-001", "**Instalador Windows x64 (`VExoPaint_Setup_x64.exe`) y Portable (`VExoPaint_Portable_x64.zip`)**", "Inno Setup con LZMA2, asociación `.vexo`, sin requerir Python/VS/Node, aviso explícito de no firmado si no hay certificado.", "vexopaint-packaging", "Inno Setup 6, 7-Zip", "pendiente"),
    ("VEXO-PERF-001", "**Benchmarks reales 1080p / 4K / 8K**", "Medición real de RAM, CPU, GPU, apertura y latencia de trazos sin datos simulados.", "vexopaint-bench", "VExoPaint Release x64", "pendiente"),
]

total = len(items) + len(extras)
blocked = sum(1 for e in extras if e[5] == "bloqueada")
pending = total - blocked

lines = [
    "# VExoPaint — Matriz Exhaustiva de Equivalencia Funcional (Clip Studio Paint EX)\n",
    "> **Referencia oficial analizada:** `https://www.clipstudio.net/en/functional_list/` (260 funciones documentadas en 14 categorías para la edición EX), `https://www.clipstudio.net/en/features/` y `https://help.clip-studio.com/en-us/`.",
    "> **Regla absoluta de verificación:** Ninguna función se marca como `implementada` o `verificada` sin compilación real, ejecución verificable y evidencia registrada.\n",
    "## Resumen de Estados\n",
    f"- **Total de entradas en la matriz:** {total} ({len(items)} oficiales CSP EX + {len(extras)} requisitos específicos VExoPaint)",
    "- **Verificadas:** 0",
    "- **Implementadas (pendientes de prueba):** 0",
    "- **En desarrollo:** 0",
    f"- **Pendientes:** {pending}",
    f"- **Bloqueadas (hardware/externo):** {blocked}\n",
    "## Leyenda de Estados\n",
    "- `pendiente`: Aún no implementada ni integrada en VExoPaint.",
    "- `en_desarrollo`: En implementación activa o integración desde base Krita.",
    "- `implementada`: Código compilado en VExoPaint, pendiente de pruebas.",
    "- `verificada`: Compilada, ejecutada y verificada con evidencia reproducible.",
    "- `bloqueada`: Bloqueada por hardware faltante, licencia o especificación propietaria no pública.\n",
]

by_cat = {}
for it in items:
    by_cat.setdefault(it["category"], []).append(it)

for cat, feats in by_cat.items():
    prefix, default_mod = cat_map.get(cat, ("GEN", "vexopaint-core"))
    lines.append(f"\n## {cat} ({len(feats)} funciones)\n")
    lines.append("| ID | Nombre y Descripción | Comportamiento Esperado (CSP EX) | Módulo Responsable | Dependencias | Estado | Pruebas Realizadas | Limitaciones Conocidas | Evidencia |")
    lines.append("|---|---|---|---|---|---|---|---|---|")
    for idx, ft in enumerate(feats, 1):
        fid = f"CSP-{prefix}-{idx:03d}"
        name = ft["name"].replace("|", "\\|")
        ex_note = ft["ex_text"].replace("|", "\\|")
        desc = f"**{name}**" + (f" ({ex_note})" if ex_note else "")
        mod = default_mod
        deps = "Qt / Krita Core"
        nl = name.lower()
        if any(k in nl for k in ["3d", "pose", "hand", "head", "lt conversion", "shading assist"]):
            mod = "vexopaint-3d (OpenGL/Assimp)"
            deps = "Qt OpenGL, Assimp, Krita Layer API"
        elif any(k in nl for k in ["webtoon", "comic", "frame", "balloon", "tone", "story", "page", "binding", "fanzine"]):
            mod = "vexopaint-comic"
            deps = "Krita Document/Vector API"
        elif any(k in nl for k in ["timelapse", "animation", "cel", "onion", "light table", "audio", "camera folder"]):
            mod = "vexopaint-animation"
            deps = "Krita Timeline, FFmpeg"
        elif any(k in nl for k in ["tablet", "pen", "wintab", "pressure", "tilt"]):
            mod = "vexopaint-tablet"
            deps = "Windows Ink, WinTab32, Qt Tablet"
        expected = f'Equivalencia funcional de "{name}" según especificación CSP EX.'
        lines.append(f"| `{fid}` | {desc} | {expected} | `{mod}` | {deps} | `pendiente` | Ninguna aún | Pendiente de compilación base e integración | — |")

lines.append("\n## Requisitos Adicionales Específicos de VExoPaint\n")
lines.append("| ID | Nombre y Descripción | Comportamiento Esperado | Módulo Responsable | Dependencias | Estado | Pruebas Realizadas | Limitaciones Conocidas | Evidencia |")
lines.append("|---|---|---|---|---|---|---|---|---|")
for fid, desc, exp, mod, deps, st in extras:
    lim = "Sin tableta gráfica física conectada en este entorno (confirmado por el usuario)." if st == "bloqueada" else "Pendiente de implementación."
    lines.append(f"| `{fid}` | {desc} | {exp} | `{mod}` | {deps} | `{st}` | Ninguna aún | {lim} | — |")

out = Path(r"F:\Discord\VExoPaint\FEATURE_PARITY.md")
out.write_text("\n".join(lines) + "\n", encoding="utf-8")
print(f"Generated {out} with {total} entries ({len(items)} CSP EX + {len(extras)} VExoPaint).")
