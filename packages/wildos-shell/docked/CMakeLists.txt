# Built against the exact KWin it runs in, like the other effects here.
find_package(ECM 6.0 REQUIRED NO_MODULE)
list(APPEND CMAKE_MODULE_PATH ${ECM_MODULE_PATH} ${ECM_FIND_MODULE_DIR})
find_package(Qt6 6.8 REQUIRED COMPONENTS DBus Qml Quick Widgets)
find_package(KWin 6.3 REQUIRED)
find_package(KF6 6.10 REQUIRED COMPONENTS Config GlobalAccel)

add_library(wildos_docked MODULE main.cpp docked.cpp docked.h dockedbus.h layout.cpp layout.h)
qt_add_resources(wildos_docked dockedqml PREFIX /wildos/docked FILES TabRow.qml Overlay.qml)
set_target_properties(wildos_docked PROPERTIES AUTOMOC ON PREFIX "")
# The factory macro declares the Q_OBJECT plugin class, so moc has to see it.
set_property(TARGET wildos_docked APPEND PROPERTY AUTOMOC_MACRO_NAMES KWIN_EFFECT_FACTORY)
target_link_libraries(wildos_docked PRIVATE KWin::kwin KF6::ConfigCore KF6::GlobalAccel Qt6::Core Qt6::Gui Qt6::DBus Qt6::Qml Qt6::Quick)

install(TARGETS wildos_docked LIBRARY DESTINATION ${QT6_INSTALL_PLUGINS}/kwin/effects/plugins)
