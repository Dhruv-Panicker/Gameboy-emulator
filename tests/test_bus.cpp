#include "gb/bus.h"
#include "test_framework.h"
#include <cstdint>
#include <vector>

TEST(bus_starts_zeroed) {
    gb::Bus bus;
    int non_zerobytes = 0;
    for (std::uint32_t address = 0xC123; address < 0x10000; ++address) {
        if (bus.read(static_cast<std::uint16_t>(address)) != 0) {
            ++non_zerobytes;
        }
    }
    CHECK_EQ(non_zerobytes, 0);
}

TEST(bus_write_then_read) {
    gb::Bus bus;
    std::uint16_t address = 0xC123;
    std::uint8_t value = 0xAB;
    bus.write(address, value);
    CHECK_EQ(bus.read(address), value);
}

TEST(bus_write_doesnt_touch_neighbouring_bytes) {
    gb::Bus bus;
    std::uint16_t address = 0xC123;
    std::uint8_t value = 0xAB;
    bus.write(address, value);
    CHECK_EQ(bus.read(address), value);
    CHECK_EQ(bus.read(address - 1), 0);
    CHECK_EQ(bus.read(address + 1), 0);
}

TEST(bus_last_address_works) {
    gb::Bus bus;
    std::uint16_t address = 0xFFFF;
    std::uint8_t value = 0xAB;
    bus.write(address, value);
    CHECK_EQ(bus.read(address), value);
}

TEST(bus_rom_load_is_visible) {
    gb::Bus bus;
    std::uint16_t address = 0x0100;
    std::uint8_t value = 0xAB;
    std::vector<std::uint8_t> rom(address + 1, 0);
    rom[address] = value;
    bus.load_rom(rom);
    CHECK_EQ(bus.read(address), value);
}

TEST(bus_rom_writes_are_ignored) {
    gb::Bus bus;
    // Load a ROM, write to 0x0000 and 0x2000,
    // check the ROM bytes didn't change.
    std::vector<std::uint8_t> rom(0x4000, 0);
    bus.load_rom(rom);
    std::uint16_t address = 0x0000;
    std::uint8_t value = 0xAB;
    bus.write(address, value);
    CHECK_EQ(bus.read(address), 0);
    address = 0x2000;
    bus.write(address, value);
    CHECK_EQ(bus.read(address), 0);

}

TEST(bus_rejects_oversized_rom) {
    // A 64 KB ROM should be refused.
    // TODO: our framework has no CHECK_THROWS yet. How would you test that
    // something throws, using try/catch and CHECK?
}

