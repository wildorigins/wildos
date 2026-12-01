add_executable(shutdown-guard
    main.cpp
    busmonitor.cpp
    desktopname.cpp
)
target_link_libraries(shutdown-guard PRIVATE Qt6::Core Qt6::DBus)
install(TARGETS shutdown-guard RUNTIME DESTINATION ${CMAKE_INSTALL_LIBEXECDIR}/wildos)
