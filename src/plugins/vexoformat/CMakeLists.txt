set(vexoimport_SOURCES
    vexo_import.cpp
)
kis_add_library(vexoimport MODULE ${vexoimport_SOURCES})
target_link_libraries(vexoimport kritaui kritalibkra)
install(TARGETS vexoimport DESTINATION ${KRITA_PLUGIN_INSTALL_DIR})

set(vexoexport_SOURCES
    vexo_export.cpp
)
kis_add_library(vexoexport MODULE ${vexoexport_SOURCES})
target_link_libraries(vexoexport kritaui kritalibkra kritaimpex)
install(TARGETS vexoexport DESTINATION ${KRITA_PLUGIN_INSTALL_DIR})
