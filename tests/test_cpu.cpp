#include "gb/cpu.h"
#include "test_framework.h"

#include <array>
#include <cstdint>

TEST(cpu_reset_sets_post_boot_registers) {
    gb::CPU cpu{};

    // Reset must restore the starting state even after registers were changed.
    cpu.A = cpu.B = cpu.C = cpu.D = cpu.E = cpu.F = cpu.H = cpu.L = 0xFF;
    cpu.SP = cpu.PC = cpu.AF = cpu.BC = cpu.DE = cpu.HL = 0xFFFF;
    cpu.reset();

    CHECK_EQ(cpu.A, 0x01);
    CHECK_EQ(cpu.F, 0xB0);
    CHECK_EQ(cpu.B, 0x00);
    CHECK_EQ(cpu.C, 0x13);
    CHECK_EQ(cpu.D, 0x00);
    CHECK_EQ(cpu.E, 0xD8);
    CHECK_EQ(cpu.H, 0x01);
    CHECK_EQ(cpu.L, 0x4D);
    CHECK_EQ(cpu.SP, 0xFFFE);
    CHECK_EQ(cpu.PC, 0x0100);
    CHECK_EQ(cpu.AF, 0x01B0);
    CHECK_EQ(cpu.BC, 0x0013);
    CHECK_EQ(cpu.DE, 0x00D8);
    CHECK_EQ(cpu.HL, 0x014D);
}

TEST(cpu_reset_sets_post_boot_flags) {
    gb::CPU cpu{};
    cpu.reset();

    CHECK(cpu.get_flag(gb::CPU::FLAG_Z));
    CHECK(!cpu.get_flag(gb::CPU::FLAG_N));
    CHECK(cpu.get_flag(gb::CPU::FLAG_H));
    CHECK(cpu.get_flag(gb::CPU::FLAG_C));
    CHECK_EQ(cpu.F & 0x0F, 0);
}

TEST(cpu_flags_can_be_set_and_cleared_independently) {
    constexpr std::array<std::uint8_t, 4> flags{
        gb::CPU::FLAG_Z, gb::CPU::FLAG_N, gb::CPU::FLAG_H, gb::CPU::FLAG_C
    };

    for (const auto flag : flags) {
        gb::CPU cpu{};

        // Turning one flag on must not affect the other flags.
        cpu.F = static_cast<std::uint8_t>(0xF0 & ~flag);
        CHECK(!cpu.get_flag(flag));
        cpu.set_flag(flag, true);
        CHECK(cpu.get_flag(flag));
        CHECK_EQ(cpu.F, 0xF0);
        cpu.set_flag(flag, true); // Setting it again leaves it on.
        CHECK_EQ(cpu.F, 0xF0);

        // Turning the same flag off must leave the other flags on.
        cpu.set_flag(flag, false);
        CHECK(!cpu.get_flag(flag));
        CHECK_EQ(cpu.F, 0xF0 & ~flag);
        cpu.set_flag(flag, false); // Clearing it again leaves it off.
        CHECK_EQ(cpu.F, 0xF0 & ~flag);
    }
}