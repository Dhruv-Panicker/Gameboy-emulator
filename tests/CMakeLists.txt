# One test program holding every test. Add new test files to this list.
add_executable(gb_tests
    test_main.cpp
    test_version.cpp
    test_bus.cpp
    test_cpu.cpp
    test_rom.cpp
)
target_link_libraries(gb_tests PRIVATE gb_core)

# Absolute path to tests/data, so tests find their files no matter which
# folder they are run from (build/debug, CI, etc.).
target_compile_definitions(gb_tests PRIVATE GB_TEST_DATA_DIR="${CMAKE_CURRENT_SOURCE_DIR}/data")

add_test(NAME gb_tests COMMAND gb_tests)
