cmake_minimum_required(VERSION 3.20)

project(RobloxSafeOverlayV2 VERSION 2.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(FetchContent)

set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(BUILD_GAMES OFF CACHE BOOL "" FORCE)

FetchContent_Declare(
    raylib
    GIT_REPOSITORY https://github.com/raysan5/raylib.git
    GIT_TAG 5.5
    GIT_SHALLOW TRUE
)

FetchContent_MakeAvailable(raylib)

add_executable(RobloxSafeOverlayV2
    src/main.cpp
    src/PlatformWindows.cpp
    src/RobloxWindowTracker.cpp
    src/SystemStats.cpp
    src/OverlayConfig.cpp
)

target_include_directories(RobloxSafeOverlayV2 PRIVATE src)

target_link_libraries(RobloxSafeOverlayV2 PRIVATE
    raylib
    user32
    shell32
)

target_compile_definitions(RobloxSafeOverlayV2 PRIVATE
    WIN32_LEAN_AND_MEAN
    NOMINMAX
)

if(MSVC)
    target_compile_options(RobloxSafeOverlayV2 PRIVATE /W4 /permissive-)
    # Hide the console while keeping a normal int main().
    target_link_options(RobloxSafeOverlayV2 PRIVATE
        /SUBSYSTEM:WINDOWS
        /ENTRY:mainCRTStartup
    )
else()
    target_compile_options(RobloxSafeOverlayV2 PRIVATE -Wall -Wextra -Wpedantic)
endif()

add_custom_command(TARGET RobloxSafeOverlayV2 POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E make_directory
        "$<TARGET_FILE_DIR:RobloxSafeOverlayV2>/shaders"
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "${CMAKE_CURRENT_SOURCE_DIR}/shaders/aurora.fs"
        "$<TARGET_FILE_DIR:RobloxSafeOverlayV2>/shaders/aurora.fs"
)
