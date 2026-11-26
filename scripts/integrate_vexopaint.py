"""Integrate VExoPaint native C++ plugins and full branding into any Krita source tree."""
import argparse
import shutil
from pathlib import Path

VEXO_ROOT = Path(__file__).resolve().parent.parent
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


def patch_main_cc(krita_root: Path):
    main_cc = krita_root / "krita" / "main.cc"
    txt = main_cc.read_text(encoding="utf-8")

    if "#include <QSplashScreen>" not in txt:
        txt = txt.replace(
            "#include <QDir>",
            "#include <QDir>\n#include <QFile>\n#include <QIcon>\n#include <QSplashScreen>",
            1,
        )

    old_about = '''    KAboutData aboutData("krita",
                            i18n("Krita"),
                            KritaVersionWrapper::versionString(true),
                            i18n("Krita is the full-featured digital art studio"),
                            KAboutLicense::GPL,
                            i18nc("@info:credit", "© 1999–2026 The Krita Developers"));
    aboutData.setHomepage(QStringLiteral("https://krita.org"));
    aboutData.setOrganizationDomain("krita.org");

    // this call sets corresponding fields of QApplication as well
    KAboutData::setApplicationData(aboutData);'''

    new_about = '''    KAboutData aboutData("krita",
                            i18n("VExoPaint"),
                            QStringLiteral("1.0.0"),
                            i18n("VExoPaint — Digital Illustration, Comic, 3D & Animation Studio"),
                            KAboutLicense::GPL,
                            i18nc("@info:credit", "© 2026 VExoPaint Project · Built on Krita Engine (GPL-3.0-or-later)"));
    aboutData.setHomepage(QStringLiteral("https://vexopaint.local"));
    aboutData.setOrganizationDomain("vexopaint.local");

    // this call sets corresponding fields of QApplication as well
    KAboutData::setApplicationData(aboutData);
    app.setApplicationDisplayName(QStringLiteral("VExoPaint"));

    {
        const QString vexoRoot = KoResourcePaths::getApplicationRoot() + QStringLiteral("/share/vexopaint");
        const QString iconPath = vexoRoot + QStringLiteral("/branding/vexopaint_logo.svg");
        if (QFile::exists(iconPath)) {
            app.setWindowIcon(QIcon(iconPath));
        }
        QFile qssFile(vexoRoot + QStringLiteral("/themes/vexopaint_dark.qss"));
        if (qssFile.open(QIODevice::ReadOnly | QIODevice::Text)) {
            app.setStyleSheet(QString::fromUtf8(qssFile.readAll()));
        }
    }'''

    if 'i18n("VExoPaint")' not in txt and old_about in txt:
        txt = txt.replace(old_about, new_about, 1)

    old_splash = '''    if (!args.noSplash()) {
        QWidget *splash = new KisSplashScreen(480);
        app.setSplashScreen(splash);
    }'''

    new_splash = '''    if (!args.noSplash()) {
        const QString vexoSplash = KoResourcePaths::getApplicationRoot() + QStringLiteral("/share/vexopaint/branding/vexopaint_splash.svg");
        if (QFile::exists(vexoSplash)) {
            QPixmap sp(vexoSplash);
            auto *splash = new QSplashScreen(sp);
            splash->show();
            app.setSplashScreen(splash);
        } else {
            QWidget *splash = new KisSplashScreen(480);
            app.setSplashScreen(splash);
        }
    }'''

    if "vexopaint_splash.svg" not in txt and old_splash in txt:
        txt = txt.replace(old_splash, new_splash, 1)

    main_cc.write_text(txt, encoding="utf-8")
    print(f"Verified VExoPaint branding in {main_cc}")


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--krita-dir", default=r"F:\VExoPaint-dev\krita", help="Path to Krita source directory")
    args = parser.parse_args()
    krita_root = Path(args.krita_dir).resolve()

    dockers_cmake = krita_root / "plugins" / "dockers" / "CMakeLists.txt"
    for d in DOCKERS:
        sync_tree(VEXO_ROOT / "src" / "plugins" / d, krita_root / "plugins" / "dockers" / d)
        ensure_subdir(dockers_cmake, d)

    impex_cmake = krita_root / "plugins" / "impex" / "CMakeLists.txt"
    for imp in IMPEX:
        sync_tree(VEXO_ROOT / "src" / "plugins" / imp, krita_root / "plugins" / "impex" / imp)
        ensure_subdir(impex_cmake, imp)

    patch_main_cc(krita_root)
    print("VExoPaint integration complete.")


if __name__ == "__main__":
    main()
