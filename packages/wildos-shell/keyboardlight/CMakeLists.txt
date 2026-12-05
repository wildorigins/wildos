# The keyboard light's timer, in KWin, which sees every key press and pointer
# movement. Built against the exact KWin it runs in, like slow keys.
find_package(ECM 6.0 REQUIRED NO_MODULE)
list(APPEND CMAKE_MODULE_PATH ${ECM_MODULE_PATH} ${ECM_FIND_MODULE_DIR})
find_package(Qt6 6.8 REQUIRED COMPONENTS DBus Quick Widgets)
find_package(KWin 6.3 REQUIRED)
find_package(KF6 6.10 REQUIRED COMPONENTS Config)

add_library(wildos_keyboardlight MODULE main.cpp keyboardlight.cpp keyboardlight.h)
set_target_properties(wildos_keyboardlight PROPERTIES AUTOMOC ON PREFIX "")
target_link_libraries(wildos_keyboardlight PRIVATE KWin::kwin KF6::ConfigCore Qt6::Core Qt6::DBus)

install(TARGETS wildos_keyboardlight LIBRARY DESTINATION ${QT6_INSTALL_PLUGINS}/kwin/plugins)
