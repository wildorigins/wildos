# A linked phone's screen, live, for the phone drawer. A module of its own,
# so the taskbar loads the decoder only once a phone's screen is shown.
find_package(Qt6 6.8 REQUIRED COMPONENTS Multimedia)
find_package(PkgConfig REQUIRED)
pkg_check_modules(LIBAV REQUIRED IMPORTED_TARGET libavcodec libavutil)

qt_add_qml_module(wildosphonescreen
    URI org.wildos.phonescreen
    VERSION 1.0
    PLUGIN_TARGET wildosphonescreen
    OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/org/wildos/phonescreen
    SOURCES phonescreen.cpp phonescreen.h stream.cpp stream.h decoder.cpp decoder.h
)
target_link_libraries(wildosphonescreen PRIVATE Qt6::Core Qt6::Gui Qt6::Qml Qt6::DBus Qt6::Multimedia PkgConfig::LIBAV)
set(PHONESCREEN_QML ${QT6_INSTALL_QML}/org/wildos/phonescreen)
install(TARGETS wildosphonescreen LIBRARY DESTINATION ${PHONESCREEN_QML})
install(FILES ${CMAKE_BINARY_DIR}/org/wildos/phonescreen/qmldir DESTINATION ${PHONESCREEN_QML})
