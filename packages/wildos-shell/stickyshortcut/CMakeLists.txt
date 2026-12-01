# Shift pressed five times for sticky keys, as on Windows. KWin 6.3's own
# sticky keys only latch once they are on, and kaccess's gesture for it
# works only on X11.
find_package(ECM 6.0 REQUIRED NO_MODULE)
list(APPEND CMAKE_MODULE_PATH ${ECM_MODULE_PATH} ${ECM_FIND_MODULE_DIR})
find_package(Qt6 6.8 REQUIRED COMPONENTS DBus Quick Widgets)
find_package(KWin 6.3 REQUIRED)
find_package(KF6 6.10 REQUIRED COMPONENTS Config)

add_library(wildos_stickyshortcut MODULE main.cpp stickyshortcut.cpp stickyshortcut.h)
set_target_properties(wildos_stickyshortcut PROPERTIES AUTOMOC ON PREFIX "")
target_link_libraries(wildos_stickyshortcut PRIVATE KWin::kwin KF6::ConfigCore Qt6::Core Qt6::DBus)

install(TARGETS wildos_stickyshortcut LIBRARY DESTINATION ${QT6_INSTALL_PLUGINS}/kwin/plugins)
