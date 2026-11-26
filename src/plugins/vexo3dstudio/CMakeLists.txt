set(VEXO_3DSTUDIO_SOURCES
    VExo3DStudioPlugin.cpp
    VExo3DStudioDock.cpp
)

kis_add_library(vexo3dstudio MODULE ${VEXO_3DSTUDIO_SOURCES})
target_link_libraries(vexo3dstudio kritaui Qt${QT_MAJOR_VERSION}::Widgets Qt${QT_MAJOR_VERSION}::Gui)
if (WIN32)
    target_link_libraries(vexo3dstudio opengl32)
endif()
install(TARGETS vexo3dstudio DESTINATION ${KRITA_PLUGIN_INSTALL_DIR})
