cmake_minimum_required(VERSION 3.21.0)
project(angle-of-arrival C)

set(CMAKE_VERBOSE_MAKEFILE ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(CMAKE_C_FLAGS
    "$ENV{CFLAGS}"
    CACHE STRING "C Flags")

set(CMAKE_C_STANDARD 23)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS ON)

set(ENABLE_SHARED_LIB ON  CACHE BOOL "" FORCE)
set(ENABLE_STATIC_LIB OFF CACHE BOOL "" FORCE)

add_subdirectory(libhackrf EXCLUDE_FROM_ALL)
# add_subdirectory(hackrf-tools)
add_subdirectory(src)