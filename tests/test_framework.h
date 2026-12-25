#pragma once

// A tiny test framework. Usage:
//
//     #include "test_framework.h"
//
//     TEST(add_sets_zero_flag) {
//         CHECK(cpu.flag_z());
//         CHECK_EQ(cpu.a, 0x00);
//     }
//
// Every TEST in every .cpp file linked into gb_tests is registered
// automatically and run by test_main.cpp. A failed CHECK prints the file,
// line and values, marks the test as failed, and keeps going, so one run
// shows every broken check.

#include <cstdint>
#include <cstdio>
#include <functional>
#include <source_location>
#include <type_traits>
#include <utility>
#include <vector>

namespace test {

struct TestCase {
    const char* name;
    std::function<void()> body;
};

// list of all registered tests.
inline std::vector<TestCase>& registry() {
    static std::vector<TestCase> tests;
    return tests;
}

// Number of failed checks in the test currently running.
inline int& current_failures() {
    static int failures = 0;
    return failures;
}

// Creating one of these (as a global) adds a test to the registry.
struct Registrar {
    Registrar(const char* name, std::function<void()> body) {
        registry().push_back({name, std::move(body)});
    }
};

//report failure 
inline void report_failure(const std::source_location& where) {
    std::printf("    FAILED at %s:%u\n", where.file_name(), static_cast<unsigned>(where.line()));
    ++current_failures();
}

// Print integers as decimal and hex: register values are easier to read in hex.
// The unary + turns uint8_t into int, so it prints as a number, not a character.
template <typename T>
void print_value(const char* label, const T& value) {
    if constexpr (std::is_integral_v<T>) {
        const auto wide = static_cast<long long>(+value);
        std::printf("      %s = %lld (0x%llX)\n", label, wide, static_cast<unsigned long long>(wide));
    } else {
        std::printf("      %s = (value not printable)\n", label);
    }
}

inline void check(bool condition, const char* expression,
                  std::source_location where = std::source_location::current()) {
    if (condition) return;
    report_failure(where);
    std::printf("      CHECK(%s)\n", expression);
}

template <typename A, typename B>
void check_eq(const A& actual, const B& expected, const char* actual_text, const char* expected_text,
              std::source_location where = std::source_location::current()) {
    bool equal;
    // std::cmp_equal rejects bool, so bools take the plain == path.
    constexpr bool both_numbers = std::is_integral_v<A> && std::is_integral_v<B> &&
                                  !std::is_same_v<A, bool> && !std::is_same_v<B, bool>;
    if constexpr (both_numbers) {
        equal = std::cmp_equal(actual, expected);  
    } else {
        equal = (actual == expected);
    }
    if (equal) return;
    report_failure(where);
    std::printf("      CHECK_EQ(%s, %s)\n", actual_text, expected_text);
    print_value("actual  ", actual);
    print_value("expected", expected);
}

}  // namespace test

#define TEST_CONCAT_INNER(a, b) a##b
#define TEST_CONCAT(a, b) TEST_CONCAT_INNER(a, b)

// Declares a test function and registers it before main() runs.
//Set of macros for defining and registering tests.
#define TEST(name)                                                            \
    static void test_##name();                                                \
    static const test::Registrar TEST_CONCAT(registrar_, name){#name, test_##name}; \
    static void test_##name()

// CHECK(condition): fails if condition is false.
#define CHECK(condition) test::check(static_cast<bool>(condition), #condition)

// CHECK_EQ(actual, expected): fails if they differ, and prints both values.
#define CHECK_EQ(actual, expected) test::check_eq((actual), (expected), #actual, #expected)
