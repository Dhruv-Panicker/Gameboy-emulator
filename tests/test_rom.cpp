#include "gb/rom.h"
#include "gb/bus.h"
#include "test_framework.h"
#include <cstdint>
#include <exception>
#include <filesystem>
#include <vector>

static std::filesystem::path data_path(const char* file_name) {
    return std::filesystem::path(GB_TEST_DATA_DIR) / file_name;
}

// known_bytes.bin holds 16 bytes: 0x01, 0x02, ..., 0x10 (byte i is i + 1).
static constexpr std::size_t kKnownBytesSize = 16;

TEST(rom_file_loads_exact_bytes) {
    std::vector<std::uint8_t> rom_data = gb::load_rom(data_path("known_bytes.bin"));
    CHECK_EQ(rom_data.size(), kKnownBytesSize);
    for (std::size_t i = 0; i < rom_data.size(); ++i) {
        CHECK_EQ(rom_data[i], i + 1);
    }
}

TEST(rom_file_missing_throws) {
    bool threw = false;
    try {
        gb::load_rom(data_path("does_not_exist.bin"));
    } catch (const std::exception &) {
        threw = true;
    }
    CHECK_EQ(threw, true);
}

TEST(rom_file_empty_throws) {
    bool threw = false;
    try {
        gb::load_rom(data_path("empty.bin"));
    } catch (const std::exception &) {
        threw = true;
    }
    CHECK_EQ(threw, true);
}

TEST(rom_file_to_bus) {
    gb::Bus bus;
    std::vector<std::uint8_t> rom_data = gb::load_rom(data_path("known_bytes.bin"));
    bus.load_rom(rom_data);
    for (std::size_t i = 0; i < rom_data.size(); ++i) {
        CHECK_EQ(bus.read(static_cast<std::uint16_t>(i)), rom_data[i]);
    }
    // The byte just past the end of the ROM data was never written.
    CHECK_EQ(bus.read(static_cast<std::uint16_t>(rom_data.size())), 0);
}
