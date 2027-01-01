# Task view and the Alt+Tab switcher moving at the monitor's own rate.
find_package(ECM 6.0 REQUIRED NO_MODULE)
list(APPEND CMAKE_MODULE_PATH ${ECM_MODULE_PATH} ${ECM_FIND_MODULE_DIR})
find_package(Qt6 6.8 REQUIRED COMPONENTS Core Gui DBus Quick Widgets)
# From Qt 6.10 the private targets are asked for by name.
if(Qt6_VERSION VERSION_GREATER_EQUAL 6.10)
    find_package(Qt6 REQUIRED COMPONENTS CorePrivate GuiPrivate)
endif()
find_package(KWin 6.3 REQUIRED)

add_library(wildos_animationrate MODULE main.cpp animationrate.cpp animationrate.h)
set_target_properties(wildos_animationrate PROPERTIES AUTOMOC ON PREFIX "")
target_link_libraries(wildos_animationrate PRIVATE KWin::kwin Qt6::Core Qt6::CorePrivate Qt6::Gui Qt6::GuiPrivate)

install(TARGETS wildos_animationrate LIBRARY DESTINATION ${QT6_INSTALL_PLUGINS}/kwin/plugins)
