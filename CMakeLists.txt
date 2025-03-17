cmake_minimum_required(VERSION 3.18)
project(Notepad+- LANGUAGES C)

find_package(PkgConfig REQUIRED)
pkg_check_modules(GTK4 REQUIRED IMPORTED_TARGET gtk4)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_executable(Notepad+- src/main.c)
target_link_libraries(Notepad+- PRIVATE PkgConfig::GTK4)
