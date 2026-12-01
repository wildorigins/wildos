add_executable(camera-mic main.cpp pyjson.cpp)
target_link_libraries(camera-mic PRIVATE Qt6::Core)
target_compile_options(camera-mic PRIVATE -Wall -Wextra)
install(TARGETS camera-mic RUNTIME DESTINATION ${CMAKE_INSTALL_LIBEXECDIR}/wildos)
