cmake_minimum_required(VERSION 3.16)
project(shephard C)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

find_package(PkgConfig REQUIRED)
pkg_check_modules(GTK REQUIRED IMPORTED_TARGET gtk4)

find_package(Threads REQUIRED)

file(GLOB SOURCES "src/*.c" miniaudio.c)

add_executable(shephard ${SOURCES})

target_include_directories(shephard PRIVATE include)

target_link_libraries(shephard PRIVATE
    PkgConfig::GTK
    Threads::Threads
    m
    dl
)
