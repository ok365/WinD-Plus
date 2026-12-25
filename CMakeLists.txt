cmake_minimum_required(VERSION 3.20)

set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")

project(WinD-Plus VERSION 1.2.2 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(WinD-Plus WIN32
    src/main.cpp
    src/config.cpp
    src/i18n.cpp
    src/window_manager.cpp
    src/update_checker.cpp
    src/resource.rc
    src/app.manifest
)

target_include_directories(WinD-Plus PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/src
    ${CMAKE_CURRENT_BINARY_DIR}
)

target_compile_definitions(WinD-Plus PRIVATE
    UNICODE
    _UNICODE
    NOMINMAX
    WIN32_LEAN_AND_MEAN
    APP_VERSION_STR="${PROJECT_VERSION}"
)

if(MSVC)
    target_compile_options(WinD-Plus PRIVATE
        /utf-8
        /W4
        /O1
    )
    target_link_options(WinD-Plus PRIVATE
        /SUBSYSTEM:WINDOWS
        /OPT:REF
        /OPT:ICF
    )
endif()

target_link_libraries(WinD-Plus PRIVATE
    user32
    gdi32
    shell32
    comctl32
    advapi32
    dwmapi
    winhttp
)
