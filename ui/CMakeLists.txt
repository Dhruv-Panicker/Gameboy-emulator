# Play mode: an SDL window around the core.
find_package(SDL2 REQUIRED CONFIG)

add_executable(gbemu main.cpp)
target_link_libraries(gbemu PRIVATE gb_core SDL2::SDL2)
