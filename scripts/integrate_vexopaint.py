"""Integrate VExoPaint native C++ plugins and branding into the Krita engine tree."""
import shutil
from pathlib import Path

VEXO_ROOT = Path(r"F:\Discord\VExoPaint")
KRITA_ROOT = Path(r"F:\VExoPaint-dev\krita")

DOCKERS = ["vexotabletdiag", "vexo3dstudio", "vexocomic"]
IMPEX = ["vexoformat"]


def sync_tree(src: Path, dst: Path):
    if dst.exists():
        shutil.rmtree(dst)
    shutil.copytree(src, dst)
    print(f"Synced {src} -> {dst}")


def ensure_subdir(cmake_file: Path, subdir: str):
    text = cmake_file.read_text(encoding="utf-8")
    entry = f"add_subdirectory({subdir})"
    if entry not in text:
        text = text.rstrip() + f"\n{entry}\n"
        cmake_file.write_text(text, encoding="utf-8")
        print(f"Added {entry} to {cmake_file}")


def main():
    dockers_cmake = KRITA_ROOT / "plugins" / "dockers" / "CMakeLists.txt"
    for d in DOCKERS:
        sync_tree(VEXO_ROOT / "src" / "plugins" / d, KRITA_ROOT / "plugins" / "dockers" / d)
        ensure_subdir(dockers_cmake, d)

    impex_cmake = KRITA_ROOT / "plugins" / "impex" / "CMakeLists.txt"
    for imp in IMPEX:
        sync_tree(VEXO_ROOT / "src" / "plugins" / imp, KRITA_ROOT / "plugins" / "impex" / imp)
        ensure_subdir(impex_cmake, imp)

    # Register VExoPaint branding application display name in krita/main.cc (non-destructive)
    main_cc = KRITA_ROOT / "krita" / "main.cc"
    txt = main_cc.read_text(encoding="utf-8")
    marker = 'app.setApplicationDisplayName(QStringLiteral("VExoPaint"));'
    if marker not in txt:
        anchor = "app.setApplicationName"
        idx = txt.find(anchor)
        if idx != -1:
            eol = txt.find("\n", idx)
            txt = txt[: eol + 1] + f"    {marker}\n" + txt[eol + 1 :]
            main_cc.write_text(txt, encoding="utf-8")
            print("Patched application display name in krita/main.cc")

    print("VExoPaint integration complete.")


if __name__ == "__main__":
    main()
