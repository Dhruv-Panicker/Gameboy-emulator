// Runs every registered TEST and returns non-zero if any failed,
#include <cstdio>
#include <cstring>
#include <exception>

#include "test_framework.h"

int main(int argc, char** argv) {
    const char* filter = argc > 1 ? argv[1] : nullptr;

    int run = 0;
    int failed = 0;
    for (const auto& test_case : test::registry()) {
        if (filter != nullptr && std::strstr(test_case.name, filter) == nullptr) continue;

        test::current_failures() = 0;

        // An exception escaping a test counts as a failure of that test only;
        // the remaining tests still run.
        try {
            test_case.body();
        } catch (const std::exception& error) {
            std::printf("    FAILED: uncaught exception: %s\n", error.what());
            ++test::current_failures();
        } catch (...) {
            std::printf("    FAILED: uncaught exception of unknown type\n");
            ++test::current_failures();
        }
        ++run;

        if (test::current_failures() == 0) {
            std::printf("[PASS] %s\n", test_case.name);
        } else {
            std::printf("[FAIL] %s\n", test_case.name);
            ++failed;
        }
    }

    std::printf("\n%d tests, %d passed, %d failed\n", run, run - failed, failed);
    return failed == 0 ? 0 : 1;
}
