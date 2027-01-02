cmake_minimum_required(VERSION 3.25)
project(wildos-ui VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
include(GNUInstallDirs)

option(WILDOS_UI_GALLERY "Build the gallery that shows every control in every state" ON)

find_package(Qt6 6.8 REQUIRED COMPONENTS Core Gui Qml Quick QuickControls2 QuickTemplates2 DBus ShaderTools)
# Qt 6.10 and later want the private parts asked for by name.
find_package(Qt6 6.12 REQUIRED COMPONENTS QuickPrivate QuickTemplates2Private)
find_package(KF6Config REQUIRED)
find_package(KF6Service REQUIRED)
find_package(KF6WindowSystem REQUIRED)

qt_standard_project_setup(REQUIRES 6.8)

# The module is laid out in the build tree exactly as it is installed, so
# the gallery (and any app built next to it) can import it before install.
set(QT_QML_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/qml)

file(GLOB QML_SOURCES RELATIVE ${CMAKE_CURRENT_SOURCE_DIR} qml/*.qml qml/*.js)
set_source_files_properties(qml/Style.qml qml/BarStyle.qml qml/Icons.qml qml/SelectionTrail.qml PROPERTIES QT_QML_SINGLETON_TYPE TRUE)
# Files in qml/ are listed by their bare names in the module.
foreach(file ${QML_SOURCES})
    get_filename_component(name ${file} NAME)
    set_source_files_properties(${file} PROPERTIES QT_RESOURCE_ALIAS ${name})
endforeach()

qt_add_qml_module(wildosui
    URI WildOS.UI
    VERSION 1.0
    PLUGIN_TARGET wildosui
    NO_PLUGIN_OPTIONAL
    QML_FILES ${QML_SOURCES}
    RESOURCES data/wildos-mark.svg
    SOURCES
        src/theme.cpp src/theme.h
        src/sharptext.cpp
        src/windowframe.cpp src/windowframe.h
        src/windowmemory.cpp src/windowmemory.h
        src/themeicon.cpp src/themeicon.h
        src/system.cpp src/system.h
        src/colourfade.cpp src/colourfade.h
        src/accessshortcuts.cpp src/accessshortcuts.h
        src/accesskeys.cpp src/accesskeys.h
        src/messagelog.cpp src/messagelog.h
        src/historyswipe.cpp src/historyswipe.h
        src/nopaste.cpp src/nopaste.h
        src/nopopupresize.cpp src/nopopupresize.h
        src/popupplace.cpp src/popupplace.h
        src/secretcopy.cpp src/secretcopy.h
        src/timeformat.cpp src/timeformat.h src/clockformat.h src/longdate.h
        src/regionformat.cpp src/regionformat.h src/regionlocale.h
        src/networkaddress.cpp src/networkaddress.h
        src/networktrust.cpp src/networktrust.h
        src/wiredports.cpp src/wiredports.h
        src/mobilehotspot.cpp src/mobilehotspot.h
        src/restartplan.cpp src/restartplan.h
        src/help.cpp src/help.h
        src/answers.cpp src/answers.h
        src/translations.cpp src/translations.h
        src/crashtrace.cpp
        src/smoothwheel.cpp src/itemsunder.h
        src/middleclick.cpp src/middleclick.h
        src/spring.cpp src/spring.h
        src/pointertrack.cpp src/pointertrack.h
        src/pressfeel.cpp src/pressfeel.h
        src/devicescale.cpp src/devicescale.h
)

# BoxShadow's and Card's shaders, built into the plugin beside the QML that
# loads them.
# 120 and 150 cover the compatibility and core profiles KWin and the apps
# get, 100es and 300es the GLES drivers.
qt_add_shaders(wildosui "wildosui-shaders"
    PREFIX /qt/qml/WildOS/UI
    GLSL "100es,120,150,300es"
    NOHLSL
    NOMSL
    FILES
        shaders/boxshadow.frag
        shaders/roundclip.vert
        shaders/roundclip.frag
)
# Drawn from C++ rather than a ShaderEffect, so Qt may draw it in batches.
qt_add_shaders(wildosui "wildosui-icon-shaders"
    PREFIX /qt/qml/WildOS/UI
    BATCHABLE
    GLSL "100es,120,150,300es"
    NOHLSL
    NOMSL
    FILES
        shaders/pixelicon.vert
        shaders/pixelicon.frag
)

target_include_directories(wildosui PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src)
target_link_libraries(wildosui PRIVATE
    Qt6::Gui Qt6::Qml Qt6::Quick Qt6::QuickControls2 Qt6::QuickPrivate Qt6::QuickTemplates2Private Qt6::DBus
    KF6::ConfigCore KF6::Service KF6::WindowSystem
)

set(WILDOS_UI_QML_DIR ${QT6_INSTALL_QML}/WildOS/UI)
install(TARGETS wildosui LIBRARY DESTINATION ${WILDOS_UI_QML_DIR})
install(FILES
    ${CMAKE_BINARY_DIR}/qml/WildOS/UI/qmldir
    ${CMAKE_BINARY_DIR}/qml/WildOS/UI/wildosui.qmltypes
    DESTINATION ${WILDOS_UI_QML_DIR})
# The installed qmldir names each script by file, and Qt reads a script it
# names from beside the qmldir, not from the copy built into the plugin, so
# one missing there fails every import of WildOS.UI: the sign-in screen,
# the taskbar and every Wild OS app.
file(GLOB QML_SCRIPTS ${CMAKE_CURRENT_SOURCE_DIR}/qml/*.js)
install(FILES ${QML_SCRIPTS} DESTINATION ${WILDOS_UI_QML_DIR})
install(FILES gallery/Gallery.qml DESTINATION ${CMAKE_INSTALL_DATADIR}/wildos-ui)
# What Windows programs' signatures are checked with in App Bridge, Files and
# wildos-run (tools/update-signing-roots.py).
install(FILES data/signing-roots.pem data/timestamp-roots.pem DESTINATION ${CMAKE_INSTALL_DATADIR}/wildos-ui)

# Opens a page of the guides from a script or a desktop file, and for UI.Help.
install(PROGRAMS data/open-help DESTINATION ${CMAKE_INSTALL_PREFIX}/libexec/wildos)

# The same translations for scripts and services (wildos-text), and for the
# start-up screen, whose words are pictures (boot-words).
add_executable(wildos-text src/text/main.cpp src/uilanguage.h)
target_include_directories(wildos-text PRIVATE src)
target_link_libraries(wildos-text PRIVATE Qt6::Core)
install(TARGETS wildos-text RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})
add_executable(boot-words src/bootwords/main.cpp src/uilanguage.h)
target_include_directories(boot-words PRIVATE src)
target_link_libraries(boot-words PRIVATE Qt6::Gui)
install(TARGETS boot-words RUNTIME DESTINATION ${CMAKE_INSTALL_PREFIX}/libexec/wildos)

if(WILDOS_UI_GALLERY)
    add_executable(wildos-ui-gallery gallery/main.cpp)
    target_link_libraries(wildos-ui-gallery PRIVATE Qt6::Gui Qt6::Qml Qt6::Quick)
    target_compile_definitions(wildos-ui-gallery PRIVATE
        WILDOS_UI_BUILD_QML="${CMAKE_BINARY_DIR}/qml"
        WILDOS_UI_GALLERY_QML="${CMAKE_CURRENT_SOURCE_DIR}/gallery/Gallery.qml")
    add_dependencies(wildos-ui-gallery wildosui)
    install(TARGETS wildos-ui-gallery RUNTIME DESTINATION ${CMAKE_INSTALL_PREFIX}/libexec/wildos)
endif()

# Touchpad scrolling on a page with something drawn over it, with the
# events arriving in a pile as they do on a busy PC, and the regional
# formats read from what Settings writes:
# cmake -DWILDOS_UI_TESTS=ON, then ctest.
option(WILDOS_UI_TESTS "Build the tests" OFF)
if(WILDOS_UI_TESTS)
    find_package(Qt6 REQUIRED COMPONENTS Test)
    enable_testing()
    add_executable(smoothwheel-test tests/smoothwheel_test.cpp)
    target_link_libraries(smoothwheel-test PRIVATE Qt6::Gui Qt6::Qml Qt6::Quick Qt6::Test)
    target_compile_definitions(smoothwheel-test PRIVATE WILDOS_UI_QML_DIR="${CMAKE_BINARY_DIR}/qml")
    add_dependencies(smoothwheel-test wildosui)
    add_test(NAME smoothwheel COMMAND smoothwheel-test)
    set_tests_properties(smoothwheel PROPERTIES ENVIRONMENT "QT_QPA_PLATFORM=offscreen")

    # KWin's side of the conversation needs a session bus of the test's own.
    add_executable(middleclick-test tests/middleclick_test.cpp)
    target_link_libraries(middleclick-test PRIVATE Qt6::Gui Qt6::Qml Qt6::Quick Qt6::DBus Qt6::Test)
    target_compile_definitions(middleclick-test PRIVATE WILDOS_UI_QML_DIR="${CMAKE_BINARY_DIR}/qml")
    add_dependencies(middleclick-test wildosui)
    add_test(NAME middleclick COMMAND dbus-run-session -- $<TARGET_FILE:middleclick-test>)
    set_tests_properties(middleclick PROPERTIES ENVIRONMENT "QT_QPA_PLATFORM=offscreen")

    # Settings' switch reaches Style over a session bus.
    add_executable(transparency-test tests/transparency_test.cpp)
    set_target_properties(transparency-test PROPERTIES AUTOMOC ON)
    target_link_libraries(transparency-test PRIVATE Qt6::Gui Qt6::Qml Qt6::Test KF6::ConfigCore)
    target_compile_definitions(transparency-test PRIVATE WILDOS_UI_QML_DIR="${CMAKE_BINARY_DIR}/qml")
    add_dependencies(transparency-test wildosui)
    add_test(NAME transparency COMMAND dbus-run-session -- $<TARGET_FILE:transparency-test>)
    set_tests_properties(transparency PROPERTIES ENVIRONMENT "QT_QPA_PLATFORM=offscreen")

    add_executable(regionformat-test tests/regionformat_test.cpp src/regionformat.cpp src/timeformat.cpp)
    set_target_properties(regionformat-test PROPERTIES AUTOMOC ON)
    target_include_directories(regionformat-test PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src)
    target_link_libraries(regionformat-test PRIVATE Qt6::Qml Qt6::DBus Qt6::Test KF6::ConfigCore)
    add_test(NAME regionformat COMMAND regionformat-test)

    add_executable(networkaddress-test tests/networkaddress_test.cpp src/networkaddress.cpp)
    set_target_properties(networkaddress-test PROPERTIES AUTOMOC ON)
    target_include_directories(networkaddress-test PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src)
    target_link_libraries(networkaddress-test PRIVATE Qt6::Qml Qt6::Test)
    add_test(NAME networkaddress COMMAND networkaddress-test)

    add_executable(wiredports-test tests/wiredports_test.cpp src/wiredports.cpp)
    set_target_properties(wiredports-test PROPERTIES AUTOMOC ON)
    target_include_directories(wiredports-test PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src)
    target_compile_definitions(wiredports-test PRIVATE MOCK_NM="${CMAKE_CURRENT_SOURCE_DIR}/tests/mock_networkmanager.py")
    target_link_libraries(wiredports-test PRIVATE Qt6::Qml Qt6::DBus Qt6::Test)
    add_test(NAME wiredports COMMAND wiredports-test)

    add_executable(restartplan-test tests/restartplan_test.cpp src/restartplan.cpp)
    set_target_properties(restartplan-test PROPERTIES AUTOMOC ON)
    target_include_directories(restartplan-test PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src)
    target_link_libraries(restartplan-test PRIVATE Qt6::Qml Qt6::Test KF6::ConfigCore)
    add_test(NAME restartplan COMMAND restartplan-test)

    add_executable(taskbarlauncher-test tests/taskbarlauncher_test.cpp src/system.cpp src/system.h)
    set_target_properties(taskbarlauncher-test PROPERTIES AUTOMOC ON)
    target_include_directories(taskbarlauncher-test PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src)
    target_link_libraries(taskbarlauncher-test PRIVATE
        Qt6::Gui Qt6::Qml Qt6::Quick Qt6::DBus Qt6::Test
        KF6::ConfigCore KF6::Service KF6::WindowSystem)
    add_test(NAME taskbarlauncher COMMAND taskbarlauncher-test)

    add_executable(coverurl-test tests/coverurl_test.cpp src/system.cpp src/system.h)
    set_target_properties(coverurl-test PROPERTIES AUTOMOC ON)
    target_include_directories(coverurl-test PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src)
    target_link_libraries(coverurl-test PRIVATE
        Qt6::Gui Qt6::Qml Qt6::Quick Qt6::DBus Qt6::Test
        KF6::ConfigCore KF6::Service KF6::WindowSystem)
    add_test(NAME coverurl COMMAND coverurl-test)

    add_executable(colourfade-test tests/colourfade_test.cpp src/colourfade.cpp src/colourfade.h)
    set_target_properties(colourfade-test PROPERTIES AUTOMOC ON)
    target_include_directories(colourfade-test PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src)
    target_link_libraries(colourfade-test PRIVATE Qt6::Gui Qt6::Test)
    add_test(NAME colourfade COMMAND colourfade-test)

    # The springs and the shared controls under a real pointer and keyboard,
    # with movement and with Reduce motion. Needs qml6-module-qttest.
    find_program(QMLTESTRUNNER qmltestrunner PATHS /usr/lib/qt6/bin NO_DEFAULT_PATH REQUIRED)
    foreach(motion 0.75 0)
        file(WRITE ${CMAKE_CURRENT_BINARY_DIR}/motion-${motion}/kdeglobals "[KDE]\nAnimationDurationFactor=${motion}\n")
        add_test(NAME controls-motion-${motion}
            COMMAND ${QMLTESTRUNNER} -input ${CMAKE_CURRENT_SOURCE_DIR}/tests/motion/tst_controls.qml)
        set_tests_properties(controls-motion-${motion} PROPERTIES ENVIRONMENT
            "QT_QPA_PLATFORM=offscreen;QML_IMPORT_PATH=${CMAKE_CURRENT_BINARY_DIR}/qml;XDG_CONFIG_HOME=${CMAKE_CURRENT_BINARY_DIR}/motion-${motion}")
    endforeach()
    foreach(motion 0.375 1.5)
        file(WRITE ${CMAKE_CURRENT_BINARY_DIR}/motion-${motion}/kdeglobals "[KDE]\nAnimationDurationFactor=${motion}\n")
        add_test(NAME pace-${motion} COMMAND ${QMLTESTRUNNER} -input ${CMAKE_CURRENT_SOURCE_DIR}/tests/motion/tst_pace.qml)
        set_tests_properties(pace-${motion} PROPERTIES ENVIRONMENT
            "QT_QPA_PLATFORM=offscreen;QML_IMPORT_PATH=${CMAKE_CURRENT_BINARY_DIR}/qml;XDG_CONFIG_HOME=${CMAKE_CURRENT_BINARY_DIR}/motion-${motion}")
    endforeach()
    add_test(NAME spring COMMAND ${QMLTESTRUNNER} -input ${CMAKE_CURRENT_SOURCE_DIR}/tests/motion/tst_spring.qml)
    set_tests_properties(spring PROPERTIES ENVIRONMENT
        "QT_QPA_PLATFORM=offscreen;QML_IMPORT_PATH=${CMAKE_CURRENT_BINARY_DIR}/qml;XDG_CONFIG_HOME=${CMAKE_CURRENT_BINARY_DIR}/motion-0.75")

    # Enter in a dialog's text field does one thing, once.
    add_test(NAME dialog-enter COMMAND ${QMLTESTRUNNER} -input ${CMAKE_CURRENT_SOURCE_DIR}/tests/dialog/tst_enter.qml)
    set_tests_properties(dialog-enter PROPERTIES ENVIRONMENT
        "QT_QPA_PLATFORM=offscreen;QML_IMPORT_PATH=${CMAKE_CURRENT_BINARY_DIR}/qml")

    # When submenus open, stay and go.
    add_test(NAME submenus COMMAND ${QMLTESTRUNNER} -input ${CMAKE_CURRENT_SOURCE_DIR}/tests/menu/tst_submenus.qml)
    set_tests_properties(submenus PROPERTIES ENVIRONMENT
        "QT_QPA_PLATFORM=offscreen;QML_IMPORT_PATH=${CMAKE_CURRENT_BINARY_DIR}/qml;XDG_CONFIG_HOME=${CMAKE_CURRENT_BINARY_DIR}/motion-0.75")

    # The button a menu drops from closes it again.
    add_test(NAME menu-toggle COMMAND ${QMLTESTRUNNER} -input ${CMAKE_CURRENT_SOURCE_DIR}/tests/menu/tst_toggle.qml)
    set_tests_properties(menu-toggle PROPERTIES ENVIRONMENT
        "QT_QPA_PLATFORM=offscreen;QML_IMPORT_PATH=${CMAKE_CURRENT_BINARY_DIR}/qml;XDG_CONFIG_HOME=${CMAKE_CURRENT_BINARY_DIR}/motion-0.75")

    # A menu's place while it opens, at a zoom with part pixels.
    add_test(NAME menu-settles COMMAND ${QMLTESTRUNNER} -input ${CMAKE_CURRENT_SOURCE_DIR}/tests/menu/tst_settles.qml)
    set_tests_properties(menu-settles PROPERTIES ENVIRONMENT
        "QT_QPA_PLATFORM=offscreen;QT_SCALE_FACTOR=1.25;QML_IMPORT_PATH=${CMAKE_CURRENT_BINARY_DIR}/qml;XDG_CONFIG_HOME=${CMAKE_CURRENT_BINARY_DIR}/motion-0.75")

    # Headings over the rows, which Qt would hide at the top of a menu.
    add_test(NAME menu-headers COMMAND ${QMLTESTRUNNER} -input ${CMAKE_CURRENT_SOURCE_DIR}/tests/menu/tst_headers.qml)
    set_tests_properties(menu-headers PROPERTIES ENVIRONMENT
        "QT_QPA_PLATFORM=offscreen;QML_IMPORT_PATH=${CMAKE_CURRENT_BINARY_DIR}/qml;XDG_CONFIG_HOME=${CMAKE_CURRENT_BINARY_DIR}/motion-0.75")

    # A menu in a window of its own is asked for at its own x and y.
    add_test(NAME menu-window COMMAND ${QMLTESTRUNNER} -input ${CMAKE_CURRENT_SOURCE_DIR}/tests/menu/tst_window.qml)
    set_tests_properties(menu-window PROPERTIES ENVIRONMENT
        "QT_QPA_PLATFORM=offscreen;QML_IMPORT_PATH=${CMAKE_CURRENT_BINARY_DIR}/qml;XDG_CONFIG_HOME=${CMAKE_CURRENT_BINARY_DIR}/motion-0.75")

    # Answers from the search service, which a stand-in plays, Show me and the
    # way into Help. Needs python3-gi.
    add_test(NAME help COMMAND dbus-run-session -- sh -c "python3 ${CMAKE_CURRENT_SOURCE_DIR}/tests/search_standin.py ${CMAKE_CURRENT_SOURCE_DIR}/tests/help/answers.json & sleep 1; exec ${QMLTESTRUNNER} -input ${CMAKE_CURRENT_SOURCE_DIR}/tests/help/tst_help.qml")
    set_tests_properties(help PROPERTIES ENVIRONMENT
        "QT_QPA_PLATFORM=offscreen;QML_IMPORT_PATH=${CMAKE_CURRENT_BINARY_DIR}/qml;WILDOS_SHOWME=${CMAKE_CURRENT_SOURCE_DIR}/tests/help/showme.json")
    add_test(NAME open-help COMMAND python3 ${CMAKE_CURRENT_SOURCE_DIR}/tests/help/open_help_test.py)
endif()

# Translations: i18n/<package>_<lang>.ts, compiled to .qm and loaded by
# WildOS.UI for the language chosen in Settings.
find_package(Qt6 REQUIRED COMPONENTS LinguistTools)
file(GLOB TS_FILES ${CMAKE_CURRENT_SOURCE_DIR}/i18n/*.ts)
set(QM_FILES)
foreach(ts ${TS_FILES})
    get_filename_component(name ${ts} NAME_WE)
    set(qm ${CMAKE_CURRENT_BINARY_DIR}/i18n/${name}.qm)
    add_custom_command(OUTPUT ${qm}
        COMMAND ${CMAKE_COMMAND} -E make_directory ${CMAKE_CURRENT_BINARY_DIR}/i18n
        COMMAND Qt6::lrelease -silent ${ts} -qm ${qm}
        DEPENDS ${ts} VERBATIM)
    list(APPEND QM_FILES ${qm})
endforeach()
add_custom_target(translations ALL DEPENDS ${QM_FILES})
install(FILES ${QM_FILES} DESTINATION ${CMAKE_INSTALL_DATADIR}/wildos/translations)
