set(VEXO_TABLETDIAG_SOURCES
    VExoTabletDiagPlugin.cpp
    VExoTabletDiagDock.cpp
)

kis_add_library(vexotabletdiag MODULE ${VEXO_TABLETDIAG_SOURCES})
target_link_libraries(vexotabletdiag kritaui)
install(TARGETS vexotabletdiag DESTINATION ${KRITA_PLUGIN_INSTALL_DIR})
