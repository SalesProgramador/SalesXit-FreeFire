cmake_minimum_required(VERSION 3.20)
project(FreeFireXit VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if(MSVC)
    add_compile_options(/W4 /permissive- /utf-8 /MP)
    add_definitions(-DUNICODE -D_UNICODE -DNOMINMAX -DWIN32_LEAN_AND_MEAN)
else()
    add_compile_options(-Wall -Wextra -Wpedantic)
endif()

set(SRC
    src/main.cpp
    src/core/memory.cpp
    src/core/process.cpp
    src/game/aimbot.cpp
    src/game/esp.cpp
    src/game/features.cpp
    src/ui/menu.cpp
    src/ui/overlay.cpp
    src/utils/config.cpp
)

add_executable(FreeFireXit WIN32 ${SRC})

target_include_directories(FreeFireXit PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)

if(WIN32)
    target_link_libraries(FreeFireXit PRIVATE
        d3d11
        dxgi
        d2d1
        dwrite
        dwmapi
        user32
        gdi32
        kernel32
        psapi
        advapi32
    )
endif()

set_target_properties(FreeFireXit PROPERTIES
    OUTPUT_NAME "FreeFireXit"
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
)

# Injector (console utility)
add_executable(FreeFireInjector injector/injector.cpp src/core/process.cpp src/core/memory.cpp)
target_include_directories(FreeFireInjector PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src)
if(WIN32)
    target_link_libraries(FreeFireInjector PRIVATE user32 kernel32 psapi advapi32)
endif()
set_target_properties(FreeFireInjector PROPERTIES
    OUTPUT_NAME "FreeFireInjector"
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
)
