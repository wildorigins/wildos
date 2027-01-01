cmake_minimum_required(VERSION 3.22)
project(wildos-link VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)

find_package(Qt6 6.8 REQUIRED COMPONENTS Core DBus Network)
find_package(Qt6Keychain REQUIRED)
find_package(OpenSSL 3 REQUIRED)
find_package(PkgConfig REQUIRED)
pkg_check_modules(OPUS REQUIRED IMPORTED_TARGET opus)
include(GNUInstallDirs)

# The protocol and the service, shared by the daemon and wildos-link-peer.
add_library(linkcore STATIC
    src/addresses.cpp src/addresses.h
    src/beacon.cpp src/beacon.h
    src/callaudio.cpp src/callaudio.h
    src/clipboard.cpp src/clipboard.h
    src/connection.cpp src/connection.h
    src/control.cpp src/control.h
    src/crypto.cpp src/crypto.h
    src/dialler.cpp src/dialler.h
    src/discovery.cpp src/discovery.h
    src/findme.cpp src/findme.h
    src/forward.cpp src/forward.h
    src/ganger.cpp src/ganger.h
    src/hid.cpp src/hid.h
    src/hotspot.cpp src/hotspot.h
    src/livescreen.cpp src/livescreen.h
    src/media.cpp src/media.h
    src/mirror.cpp src/mirror.h
    src/notifications.cpp src/notifications.h
    src/offers.cpp src/offers.h
    src/onetimecode.cpp src/onetimecode.h
    src/packet.cpp src/packet.h
    src/pairing.cpp src/pairing.h
    src/payload.cpp src/payload.h
    src/service.cpp src/service.h
    src/share.cpp src/share.h
    src/splice.cpp src/splice.h
    src/store.cpp src/store.h
    src/syncthing.cpp src/syncthing.h
    src/telephony.cpp src/telephony.h
    src/texts.cpp src/texts.h src/textsrelay.cpp
    src/tlssocket.cpp src/tlssocket.h
)
target_link_libraries(linkcore PUBLIC Qt6::Core Qt6::DBus Qt6::Network qt6keychain OpenSSL::Crypto OpenSSL::SSL PkgConfig::OPUS)

add_executable(wildos-link src/main.cpp)
target_link_libraries(wildos-link PRIVATE linkcore)

add_executable(wildos-link-peer tools/peer.cpp)
target_link_libraries(wildos-link-peer PRIVATE linkcore)

# Phone approval for root actions: the checker the PAM side runs, and the
# registry of phones allowed to approve (installed under two names).
add_executable(wildos-link-approve tools/approve.cpp)
target_link_libraries(wildos-link-approve PRIVATE linkcore)
add_executable(wildos-link-approvers tools/approvers.cpp)
target_link_libraries(wildos-link-approvers PRIVATE linkcore)

# What only root may set on the Bluetooth adapter while a phone is used from
# this PC. Run through pkexec by the daemon (src/control.h).
add_executable(wildos-link-radio tools/radio.cpp)
target_link_libraries(wildos-link-radio PRIVATE Qt6::Core)

# "Send to your phone" in Share menus, on the desktop only.
find_package(Qt6 COMPONENTS Gui QUIET)
find_package(KF6Purpose QUIET)
find_package(KF6CoreAddons QUIET)
if(KF6Purpose_FOUND AND KF6CoreAddons_FOUND)
    add_library(wildoslinkplugin MODULE purpose/wildoslinkplugin.cpp)
    set_target_properties(wildoslinkplugin PROPERTIES PREFIX "")
    target_link_libraries(wildoslinkplugin PRIVATE KF6::Purpose KF6::CoreAddons Qt6::DBus)
    install(TARGETS wildoslinkplugin DESTINATION ${CMAKE_INSTALL_LIBDIR}/qt6/plugins/kf6/purpose)
endif()

# phone:/ for Files, on the desktop only.
find_package(KF6KIO QUIET)
if(KF6KIO_FOUND)
    add_library(kio_phone MODULE kio/phoneworker.cpp)
    set_target_properties(kio_phone PROPERTIES PREFIX "" OUTPUT_NAME phone)
    target_link_libraries(kio_phone PRIVATE KF6::KIOCore Qt6::DBus)
    install(TARGETS kio_phone DESTINATION ${CMAKE_INSTALL_LIBDIR}/qt6/plugins/kf6/kio)
endif()

install(TARGETS wildos-link DESTINATION ${CMAKE_INSTALL_LIBEXECDIR}/wildos)
install(TARGETS wildos-link-peer DESTINATION ${CMAKE_INSTALL_BINDIR})
install(TARGETS wildos-link-radio DESTINATION ${CMAKE_INSTALL_LIBEXECDIR}/wildos)
install(TARGETS wildos-link-approve DESTINATION ${CMAKE_INSTALL_LIBEXECDIR}/wildos)
install(PROGRAMS $<TARGET_FILE:wildos-link-approvers> DESTINATION ${CMAKE_INSTALL_LIBEXECDIR}/wildos RENAME wildos-link-approvers-add)
install(PROGRAMS $<TARGET_FILE:wildos-link-approvers> DESTINATION ${CMAKE_INSTALL_LIBEXECDIR}/wildos RENAME wildos-link-approvers-remove)
install(FILES data/org.wildos.link.policy DESTINATION ${CMAKE_INSTALL_DATADIR}/polkit-1/actions)
install(FILES data/org.wildos.Link.xml data/org.wildos.Link.Live.xml data/org.wildos.Link.Control.xml data/org.wildos.Link.Mirror.xml data/org.wildos.Link.Messages.xml DESTINATION ${CMAKE_INSTALL_DATADIR}/dbus-1/interfaces)
install(FILES data/wildos-link.service DESTINATION ${CMAKE_INSTALL_PREFIX}/lib/systemd/user)
install(FILES data/org.wildos.Link.service DESTINATION ${CMAKE_INSTALL_DATADIR}/dbus-1/services)
# NetworkManager ignores a profile anyone but root can read.
install(FILES data/phone-link-usb.nmconnection DESTINATION ${CMAKE_INSTALL_PREFIX}/lib/NetworkManager/system-connections
    PERMISSIONS OWNER_READ OWNER_WRITE)

# Translations: i18n/<package>_<lang>.ts, compiled to .qm and loaded by
# src/language.h for the language chosen in Settings.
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

option(BUILD_TESTING "Build the self-test" ON)
if(BUILD_TESTING)
    enable_testing()
    add_executable(wildos-link-selftest tests/selftest.cpp)
    target_link_libraries(wildos-link-selftest PRIVATE linkcore)
    add_test(NAME selftest COMMAND wildos-link-selftest)
    # Two linked devices mirroring folders through real Syncthing engines;
    # run by hand (wildos-link-mirrortest DIR), as it needs syncthing.
    add_executable(wildos-link-mirrortest tests/mirrortest.cpp)
    target_link_libraries(wildos-link-mirrortest PRIVATE linkcore)
endif()
