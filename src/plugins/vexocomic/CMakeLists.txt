set(VEXO_COMIC_SOURCES
    VExoComicPlugin.cpp
    VExoComicDock.cpp
)

kis_add_library(vexocomic MODULE ${VEXO_COMIC_SOURCES})
target_link_libraries(vexocomic kritaui Qt${QT_MAJOR_VERSION}::Widgets Qt${QT_MAJOR_VERSION}::Gui)
install(TARGETS vexocomic DESTINATION ${KRITA_PLUGIN_INSTALL_DIR})
