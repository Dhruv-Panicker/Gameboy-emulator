# One test program holding every test. Add new test files to this list.
add_executable(gb_tests
    test_main.cpp
    test_version.cpp
)
target_link_libraries(gb_tests PRIVATE gb_core)

add_test(NAME gb_tests COMMAND gb_tests)
