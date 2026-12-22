// Placeholder test so the suite has something to run.
// Delete it once real CPU tests exist.
#include <cstring>

#include "gb/version.h"
#include "test_framework.h"

TEST(version_is_not_empty) {
    CHECK(std::strlen(gb::version()) > 0);
}
