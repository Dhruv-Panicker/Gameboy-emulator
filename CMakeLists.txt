cmake_minimum_required(VERSION 3.20)
project(gameboy_emulator LANGUAGES CXX)

# ---- Language settings --------------------------------------------------------
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)                  # plain C++20, no compiler-specific extras
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)          # lets editors/clangd understand the project

# ---- Build types ----------------------------------------------------------------
# Debug     : no optimisation, full debug info. Everyday work.
# Release   : full optimisation. For playing and benchmarking.
# Sanitize  : debug info + AddressSanitizer + UndefinedBehaviorSanitizer.
#             Crashes immediately, with a report, on memory bugs or undefined behaviour.
set(GB_BUILD_TYPES Debug Release Sanitize)
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Debug CACHE STRING "Build type" FORCE)
endif()
set_property(CACHE CMAKE_BUILD_TYPE PROPERTY STRINGS ${GB_BUILD_TYPES})
if(NOT CMAKE_BUILD_TYPE IN_LIST GB_BUILD_TYPES)
    message(FATAL_ERROR "Unknown build type '${CMAKE_BUILD_TYPE}'. Use one of: ${GB_BUILD_TYPES}")
endif()

set(GB_SANITIZE_FLAGS -fsanitize=address,undefined -fno-sanitize-recover=undefined -fno-omit-frame-pointer)
set(CMAKE_CXX_FLAGS_SANITIZE "-O1 -g" CACHE STRING "" FORCE)
set(CMAKE_EXE_LINKER_FLAGS_SANITIZE "" CACHE STRING "" FORCE)
set(CMAKE_SHARED_LINKER_FLAGS_SANITIZE "" CACHE STRING "" FORCE)
mark_as_advanced(CMAKE_CXX_FLAGS_SANITIZE CMAKE_EXE_LINKER_FLAGS_SANITIZE CMAKE_SHARED_LINKER_FLAGS_SANITIZE)

# One shared "settings" target that every other target links to,
# so warnings and sanitizer flags are defined in exactly one place.
add_library(gb_options INTERFACE)
target_compile_options(gb_options INTERFACE
    -Wall -Wextra -Wpedantic -Wshadow
    $<$<CONFIG:Sanitize>:${GB_SANITIZE_FLAGS}>
)
target_link_options(gb_options INTERFACE
    $<$<CONFIG:Sanitize>:${GB_SANITIZE_FLAGS}>
)

# ---- What to build ---------------------------------------------------------------
# The frontend needs SDL2. Turn it off for headless builds (CI, training mode).
option(GB_BUILD_FRONTEND "Build the SDL play-mode frontend" ON)
option(GB_BUILD_TESTS "Build the tests" ON)

add_subdirectory(core)

if(GB_BUILD_FRONTEND)
    add_subdirectory(frontend)
endif()

if(GB_BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()
