cmake_minimum_required(VERSION 3.25)
project(wildos-mail VERSION 0.1.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
include(GNUInstallDirs)

find_package(Qt6 6.8 REQUIRED COMPONENTS Core Gui Widgets DBus Network Pdf PrintSupport Qml Quick QuickControls2 ShaderTools Svg WebEngineCore WebEngineQuick)
find_package(Qt6Keychain REQUIRED)
find_package(KF6Sonnet REQUIRED)
find_package(KF6StatusNotifierItem REQUIRED)
find_package(litehtml REQUIRED)
find_package(PkgConfig REQUIRED)
pkg_check_modules(CAMEL REQUIRED IMPORTED_TARGET camel-1.2)
pkg_check_modules(EDS REQUIRED IMPORTED_TARGET libedataserver-1.2)
pkg_check_modules(ECAL REQUIRED IMPORTED_TARGET libecal-2.0)
pkg_check_modules(EBOOK REQUIRED IMPORTED_TARGET libebook-1.2)
pkg_check_modules(EBACKEND REQUIRED IMPORTED_TARGET libebackend-1.2)
pkg_check_modules(SQLITE REQUIRED IMPORTED_TARGET sqlite3)
pkg_check_modules(GIO REQUIRED IMPORTED_TARGET gio-2.0)
pkg_check_modules(GPGME REQUIRED IMPORTED_TARGET gpgme)

qt_standard_project_setup(REQUIRES 6.8)

# tests/accounts/run.sh builds the same program around a QML test runner in
# place of main.cpp, so its tests drive the real engine and pages.
option(WILDOS_MAIL_ACCOUNT_TESTS "Build Mail as its own account tests" OFF)
if(WILDOS_MAIL_ACCOUNT_TESTS)
    find_package(Qt6 REQUIRED COMPONENTS QuickTest)
    qt_add_executable(wildos-mail tests/accounts/main.cpp)
    target_link_libraries(wildos-mail PRIVATE Qt6::QuickTest)
else()
    qt_add_executable(wildos-mail src/main.cpp)
endif()
target_compile_definitions(wildos-mail PRIVATE WILDOS_MAIL_VERSION="${PROJECT_VERSION}" QT_NO_KEYWORDS)

file(GLOB QML_SOURCES RELATIVE ${CMAKE_CURRENT_SOURCE_DIR} qml/*.qml qml/*.js)
set_source_files_properties(qml/MailIcons.qml PROPERTIES QT_QML_SINGLETON_TYPE TRUE)
set_source_files_properties(qml/MailPrefs.qml PROPERTIES QT_QML_SINGLETON_TYPE TRUE)
set_source_files_properties(qml/MailStyle.qml PROPERTIES QT_QML_SINGLETON_TYPE TRUE)
foreach(file ${QML_SOURCES})
    get_filename_component(name ${file} NAME)
    set_source_files_properties(${file} PROPERTIES QT_RESOURCE_ALIAS ${name})
endforeach()

qt_add_qml_module(wildos-mail
    URI WildOS.Mail
    QML_FILES ${QML_SOURCES}
    RESOURCES data/litehtml-master.css data/caught-up.svg
    SOURCES
        src/camelsession.cpp src/camelsession.h
        src/accounts.cpp src/accounts.h
        src/models.cpp src/models.h
        src/threads.cpp src/threads.h
        src/muted.cpp src/muted.h
        src/savedsearches.cpp src/savedsearches.h
        src/mailengine.cpp src/mailengine.h
        src/messageview.cpp src/messageview.h
        src/crypt.cpp src/crypt.h
        src/keyring.cpp src/keyring.h
        src/attachmentpreview.cpp src/attachmentpreview.h
        src/officepreview.cpp src/officepreview.h
        src/htmlview.cpp src/htmlview.h
        src/mailpage.cpp src/mailpage.h
        src/pagesource.h
        src/links.cpp src/links.h
        src/logincode.cpp src/logincode.h
        src/sendercheck.cpp src/sendercheck.h
        src/printdialog.cpp src/printdialog.h
        src/composer.cpp src/composer.h
        src/autoconfig.cpp src/autoconfig.h
        src/mailaddress.cpp src/mailaddress.h
        src/connectioncheck.cpp src/connectioncheck.h
        src/notifier.cpp src/notifier.h
        src/formatter.cpp src/formatter.h
        src/spellcheck.cpp src/spellcheck.h
        src/autocorrect.cpp src/autocorrect.h
        src/squiggle.h
        src/quoted.h
        src/nowebloads.h
        src/googlesignin.cpp src/googlesignin.h
        src/microsoftsignin.cpp src/microsoftsignin.h
        src/calendarengine.cpp src/calendarengine.h
        src/reminders.cpp src/reminders.h
        src/peopleengine.cpp src/peopleengine.h
        src/tasksengine.cpp src/tasksengine.h
        src/dnsquery.cpp src/dnsquery.h
        src/senderimages.cpp src/senderimages.h
        src/dataservice.cpp src/dataservice.h
        src/searchindex.cpp src/searchindex.h
        src/focused.cpp src/focused.h
        src/mailtray.cpp src/mailtray.h
        src/workoffline.cpp src/workoffline.h
        src/mailnetwork.h
        src/mailmarkup.h
        src/apps.h
        src/formats.h
)

qt_add_shaders(wildos-mail "wildos-mail-shaders"
    PREFIX /qt/qml/WildOS/Mail
    GLSL "100es,120,150,300es"
    NOHLSL
    NOMSL
    FILES
        shaders/daypicture.frag
)

option(WILDOS_MAIL_TESTS "Build Mail's unit tests" OFF)
if(WILDOS_MAIL_TESTS)
    enable_testing()
    find_package(Qt6 REQUIRED COMPONENTS Test)
    add_executable(mailmarkup-test tests/markup/mailmarkup_test.cpp)
    set_target_properties(mailmarkup-test PROPERTIES AUTOMOC ON)
    target_include_directories(mailmarkup-test PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src)
    target_link_libraries(mailmarkup-test PRIVATE Qt6::Core Qt6::Test)
    add_test(NAME mailmarkup COMMAND mailmarkup-test)
    add_executable(logincode-test tests/logincode/logincode_test.cpp src/logincode.cpp)
    set_target_properties(logincode-test PROPERTIES AUTOMOC ON)
    target_include_directories(logincode-test PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src)
    target_link_libraries(logincode-test PRIVATE Qt6::Core Qt6::DBus Qt6::Gui Qt6::Test)
    add_test(NAME logincode COMMAND logincode-test)
endif()

target_include_directories(wildos-mail PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src)

target_link_libraries(wildos-mail PRIVATE Qt6::Widgets
    resolv
    Qt6::Gui Qt6::DBus Qt6::Network Qt6::PrintSupport Qt6::Qml Qt6::Quick Qt6::QuickControls2 Qt6::Svg
    qt6keychain
    KF6::SonnetCore
    KF6::StatusNotifierItem
    litehtml
    PkgConfig::CAMEL
    PkgConfig::EDS
    PkgConfig::ECAL
    PkgConfig::EBOOK
    PkgConfig::EBACKEND
    PkgConfig::SQLITE
    PkgConfig::GPGME
)

set(WEB_QML web/PageView.qml web/WebBody.qml)
set_source_files_properties(web/WebBody.qml PROPERTIES QT_RESOURCE_ALIAS WebBody.qml)
set_source_files_properties(web/PageView.qml PROPERTIES QT_RESOURCE_ALIAS PageView.qml)
set_source_files_properties(web/page.js PROPERTIES QT_RESOURCE_ALIAS page.js)
# Formatted mail is drawn by the browser engine, which is large: it is in a
# plug-in of its own, so it is only loaded for the first such message.
qt_add_qml_module(wildos-mail-web
    URI WildOS.MailWeb
    PLUGIN_TARGET wildos-mail-web
    OUTPUT_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}/qmlmodules/WildOS/MailWeb
    QML_FILES ${WEB_QML}
    RESOURCES web/page.js
    SOURCES web/mailweb.cpp web/mailweb.h src/pagesource.h
    NO_CACHEGEN
)
target_include_directories(wildos-mail-web PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/web)
target_compile_definitions(wildos-mail-web PRIVATE QT_NO_KEYWORDS)
target_link_libraries(wildos-mail-web PRIVATE Qt6::Pdf Qt6::Qml Qt6::Quick Qt6::WebEngineCore Qt6::WebEngineQuick)
install(TARGETS wildos-mail-web LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}/qt6/qml/WildOS/MailWeb)
install(FILES ${CMAKE_CURRENT_BINARY_DIR}/qmlmodules/WildOS/MailWeb/qmldir DESTINATION ${CMAKE_INSTALL_LIBDIR}/qt6/qml/WildOS/MailWeb)

install(TARGETS wildos-mail RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})

# Work offline's network monitor for evolution-data-server (src/workoffline.cpp).
add_library(wildos-work-offline MODULE gio/offlinemonitor.c)
target_link_libraries(wildos-work-offline PRIVATE PkgConfig::GIO)
set_target_properties(wildos-work-offline PROPERTIES PREFIX "lib" C_VISIBILITY_PRESET hidden)
install(TARGETS wildos-work-offline LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}/gio/modules)
# Calendar is the same program started by another name (main.cpp).
install(CODE "execute_process(COMMAND ${CMAKE_COMMAND} -E create_symlink wildos-mail \$ENV{DESTDIR}${CMAKE_INSTALL_FULL_BINDIR}/wildos-calendar)")

install(FILES data/org.wildos.mail.desktop data/org.wildos.calendar.desktop DESTINATION ${CMAKE_INSTALL_DATADIR}/applications)
install(FILES data/org.wildos.mail.metainfo.xml DESTINATION ${CMAKE_INSTALL_DATADIR}/metainfo)
install(FILES data/org.wildos.mail.svg data/org.wildos.calendar.svg DESTINATION ${CMAKE_INSTALL_DATADIR}/icons/hicolor/scalable/apps)
install(FILES data/org.wildos.Mail.Data.service DESTINATION ${CMAKE_INSTALL_DATADIR}/dbus-1/services)
install(FILES data/org.wildos.calendar-reminders.desktop data/org.wildos.mail-background.desktop DESTINATION ${CMAKE_INSTALL_SYSCONFDIR}/xdg/autostart)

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
