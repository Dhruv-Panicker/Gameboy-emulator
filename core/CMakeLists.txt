# The emulator core: a plain C++ library.
# It must NOT depend on SDL or any windowing code, so the same core can run
# headless in training mode. SDL is deliberately not linked here, so an
# accidental #include <SDL.h> in core/ fails to compile.
add_library(gb_core STATIC
    src/version.cpp
    src/bus.cpp
    src/cpu.cpp
    src/rom.cpp
)

target_include_directories(gb_core PUBLIC include)
target_link_libraries(gb_core PUBLIC gb_options)
