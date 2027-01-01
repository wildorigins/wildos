# Sign-in codes from Messages, typed into the box that waits for one.
find_package(ECM 6.0 REQUIRED NO_MODULE)
list(APPEND CMAKE_MODULE_PATH ${ECM_MODULE_PATH} ${ECM_FIND_MODULE_DIR})
find_package(Qt6 6.8 REQUIRED COMPONENTS DBus Gui Quick Widgets)
find_package(KWin 6.3 REQUIRED)

add_library(wildos_codefill MODULE main.cpp codefill.cpp codefill.h box.h)
set_target_properties(wildos_codefill PROPERTIES AUTOMOC ON PREFIX "")
# KWin's textinput_v3.h needs textinput.h, which kwin-dev 6.3 leaves out. A
# kwin-dev that has it is used first.
target_include_directories(wildos_codefill PRIVATE kwin)
target_link_libraries(wildos_codefill PRIVATE KWin::kwin Qt6::Core Qt6::Gui Qt6::DBus)

install(TARGETS wildos_codefill LIBRARY DESTINATION ${QT6_INSTALL_PLUGINS}/kwin/plugins)
