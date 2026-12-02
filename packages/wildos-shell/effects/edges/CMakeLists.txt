# Built against the exact KWin it runs in, like the other effects here.
find_package(ECM 6.0 REQUIRED NO_MODULE)
list(APPEND CMAKE_MODULE_PATH ${ECM_MODULE_PATH} ${ECM_FIND_MODULE_DIR})
find_package(Qt6 6.8 REQUIRED COMPONENTS DBus Quick Widgets)
find_package(KWin 6.3 REQUIRED)

add_library(wildos_edges MODULE edges.cpp edges.h)
set_target_properties(wildos_edges PROPERTIES AUTOMOC ON PREFIX "")
# The factory macro declares the Q_OBJECT plugin class, so moc has to see it.
set_property(TARGET wildos_edges APPEND PROPERTY AUTOMOC_MACRO_NAMES KWIN_EFFECT_FACTORY)
target_link_libraries(wildos_edges PRIVATE KWin::kwin Qt6::Core Qt6::Gui)

install(TARGETS wildos_edges LIBRARY DESTINATION ${QT6_INSTALL_PLUGINS}/kwin/effects/plugins)
