# The camera privacy key's on-screen display. Qt has no key for it, so only
# KWin, which sees the raw key codes, can notice it.
find_package(ECM 6.0 REQUIRED NO_MODULE)
list(APPEND CMAKE_MODULE_PATH ${ECM_MODULE_PATH} ${ECM_FIND_MODULE_DIR})
find_package(Qt6 6.8 REQUIRED COMPONENTS DBus Quick Widgets)
find_package(KWin 6.3 REQUIRED)

add_library(wildos_camerakey MODULE main.cpp camerakey.cpp camerakey.h)
set_target_properties(wildos_camerakey PROPERTIES AUTOMOC ON PREFIX "")
target_link_libraries(wildos_camerakey PRIVATE KWin::kwin Qt6::Core Qt6::DBus)

install(TARGETS wildos_camerakey LIBRARY DESTINATION ${QT6_INSTALL_PLUGINS}/kwin/plugins)
