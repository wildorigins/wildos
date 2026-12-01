# Double-clicking a window's top or bottom edge makes it full height, as on
# Windows. KWin only acts on a double click on the title bar.
find_package(ECM 6.0 REQUIRED NO_MODULE)
list(APPEND CMAKE_MODULE_PATH ${ECM_MODULE_PATH} ${ECM_FIND_MODULE_DIR})
find_package(Qt6 6.8 REQUIRED COMPONENTS Gui Quick Widgets)
find_package(KWin 6.3 REQUIRED)

add_library(wildos_edgedoubleclick MODULE main.cpp edgedoubleclick.cpp edgedoubleclick.h)
set_target_properties(wildos_edgedoubleclick PROPERTIES AUTOMOC ON PREFIX "")
target_link_libraries(wildos_edgedoubleclick PRIVATE KWin::kwin Qt6::Core Qt6::Gui)

install(TARGETS wildos_edgedoubleclick LIBRARY DESTINATION ${QT6_INSTALL_PLUGINS}/kwin/plugins)
