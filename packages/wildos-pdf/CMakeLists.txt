cmake_minimum_required(VERSION 3.25)
project(wildos-pdf VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
include(GNUInstallDirs)

find_package(Qt6 6.8 REQUIRED COMPONENTS Core Gui Widgets DBus PrintSupport Qml Quick QuickControls2 Svg)
find_package(Qt6Keychain REQUIRED)
find_package(PkgConfig REQUIRED)
pkg_check_modules(POPPLER REQUIRED IMPORTED_TARGET poppler-qt6)
pkg_check_modules(ARCHIVE REQUIRED IMPORTED_TARGET libarchive)
pkg_check_modules(DJVU REQUIRED IMPORTED_TARGET ddjvuapi)
pkg_check_modules(TIFF REQUIRED IMPORTED_TARGET libtiff-4)
pkg_check_modules(MOBI REQUIRED IMPORTED_TARGET libmobi)
# Read aloud speaks through Speech Dispatcher.
pkg_check_modules(SPEECHD REQUIRED IMPORTED_TARGET speech-dispatcher)

qt_standard_project_setup(REQUIRES 6.8)

qt_add_executable(wildos-pdf src/main.cpp)
target_compile_definitions(wildos-pdf PRIVATE WILDOS_PDF_VERSION="${PROJECT_VERSION}" QT_NO_KEYWORDS
    WILDOS_PDF_FONTS="${CMAKE_INSTALL_FULL_DATADIR}/wildos-pdf/fonts")

file(GLOB QML_SOURCES RELATIVE ${CMAKE_CURRENT_SOURCE_DIR} qml/*.qml)
set_source_files_properties(qml/PdfIcons.qml PROPERTIES QT_QML_SINGLETON_TYPE TRUE)
foreach(file ${QML_SOURCES})
    get_filename_component(name ${file} NAME)
    set_source_files_properties(${file} PROPERTIES QT_RESOURCE_ALIAS ${name})
endforeach()

qt_add_qml_module(wildos-pdf
    URI WildOS.PDF
    QML_FILES ${QML_SOURCES}
    RESOURCES data/wildos-pdf.svg
    SOURCES
        src/reader.cpp src/reader.h
        src/library.cpp src/library.h
        src/book.cpp src/book.h
        src/booklayout.cpp src/booklayout.h
        src/bookfile.cpp src/bookfile.h
        src/bookhtml.cpp src/bookhtml.h
        src/bookmodel.h src/readingsource.h
        src/comic.cpp src/comic.h
        src/packed.cpp src/packed.h
        src/makepdf.cpp src/makepdf.h
        src/pagesource.cpp src/pagesource.h
        src/document.cpp src/document.h
        src/arranger.cpp src/arranger.h
        src/darkpage.cpp src/darkpage.h
        src/printdialog.cpp src/printdialog.h
        src/history.cpp src/history.h
        src/langdetect.cpp src/langdetect.h
        src/pageprovider.cpp src/pageprovider.h
        src/readaloud.cpp src/readaloud.h
        src/signatures.cpp src/signatures.h
)

target_include_directories(wildos-pdf PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src)

target_link_libraries(wildos-pdf PRIVATE
    Qt6::Widgets Qt6::Gui Qt6::DBus Qt6::PrintSupport Qt6::Qml Qt6::Quick Qt6::QuickControls2 Qt6::Svg
    qt6keychain
    PkgConfig::POPPLER
    PkgConfig::SPEECHD
    PkgConfig::ARCHIVE
    PkgConfig::DJVU
    PkgConfig::TIFF
    PkgConfig::MOBI
    hyphen
)

if(WILDOS_PDF_TESTS)
    enable_testing()
    qt_add_executable(langdetect-test tests/langdetect_test.cpp src/langdetect.cpp)
    target_include_directories(langdetect-test PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src)
    target_link_libraries(langdetect-test PRIVATE Qt6::Core)
    add_test(NAME langdetect COMMAND langdetect-test)
    qt_add_executable(darkpage-test tests/darkpage_test.cpp src/darkpage.cpp)
    target_include_directories(darkpage-test PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src)
    target_link_libraries(darkpage-test PRIVATE Qt6::Gui PkgConfig::POPPLER)
    add_test(NAME darkpage COMMAND darkpage-test)
    qt_add_executable(book-test tests/book_test.cpp src/bookfile.cpp src/bookhtml.cpp src/booklayout.cpp src/packed.cpp)
    target_include_directories(book-test PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src)
    target_link_libraries(book-test PRIVATE Qt6::Gui Qt6::Svg PkgConfig::ARCHIVE PkgConfig::MOBI hyphen)
    add_test(NAME book COMMAND book-test)
endif()

install(TARGETS wildos-pdf RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})
install(FILES data/org.wildos.pdf.desktop DESTINATION ${CMAKE_INSTALL_DATADIR}/applications)
install(DIRECTORY data/fonts/ DESTINATION ${CMAKE_INSTALL_DATADIR}/wildos-pdf/fonts)
install(PROGRAMS data/pdf-print-preview DESTINATION ${CMAKE_INSTALL_LIBEXECDIR}/wildos)
install(FILES data/org.wildos.pdf.metainfo.xml DESTINATION ${CMAKE_INSTALL_DATADIR}/metainfo)
# Also in the WildOS icon theme (wildos-branding); here too so Reader has its
# icon under any theme.
install(FILES data/wildos-pdf.svg DESTINATION ${CMAKE_INSTALL_DATADIR}/icons/hicolor/scalable/apps)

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
