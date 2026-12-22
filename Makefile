# Shortcuts for the CMake commands. CMake still does the real work.
#
#   make                  build (debug)
#   make test             build, then run the tests
#   make run              build, then open the emulator window
#   make clean            delete the build folder
#
# Pick another build type with PRESET:
#   make test PRESET=sanitize
#   make run  PRESET=release

PRESET ?= debug
BUILD_DIR := build/$(PRESET)

.PHONY: build test run clean

build: $(BUILD_DIR)/CMakeCache.txt
	cmake --build --preset $(PRESET)

# Configure only if this build folder hasn't been set up yet.
$(BUILD_DIR)/CMakeCache.txt:
	cmake --preset $(PRESET)

test: build
	ctest --preset $(PRESET)

run: build
	./$(BUILD_DIR)/ui/gbemu

clean:
	rm -rf $(BUILD_DIR)
