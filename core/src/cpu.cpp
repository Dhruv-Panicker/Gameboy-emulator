#include "gb/cpu.h"

namespace gb {

    CPU::CPU() {
        reset();
    }

    void CPU::reset() {
        A = 0x01;
        B = 0;
        C = 0x13;
        D = 0;
        E = 0xD8;
        F = 0xB0;
        H = 0x01;
        L = 0x4D;
        PC = 0x0100;
        SP = 0xFFFE;
    }

    std::uint16_t CPU::AF() const {
        return (static_cast<std::uint16_t>(A) << 8) | F;
    }
    void CPU::set_AF(std::uint16_t value) {
        A = static_cast<std::uint8_t>(value >> 8);
        F = static_cast<std::uint8_t>(value & 0xF0);
    }
    std::uint16_t CPU::BC() const {
        return (static_cast<std::uint16_t>(B) << 8) | C;
    }
    void CPU::set_BC(std::uint16_t value) {
        B = static_cast<std::uint8_t>(value >> 8);
        C = static_cast<std::uint8_t>(value & 0xFF);
    }

    std::uint16_t CPU::DE() const {
        return (static_cast<std::uint16_t>(D) << 8) | E;
    }
    void CPU::set_DE(std::uint16_t value) {
        D = static_cast<std::uint8_t>(value >> 8);
        E = static_cast<std::uint8_t>(value & 0xFF);
    }

    std::uint16_t CPU::HL() const {
        return (static_cast<std::uint16_t>(H) << 8) | L;
    }
    void CPU::set_HL(std::uint16_t value) {
        H = static_cast<std::uint8_t>(value >> 8);
        L = static_cast<std::uint8_t>(value & 0xFF);
    }

    bool CPU::get_flag(std::uint8_t flag) const {
        return (F & flag) != 0;
    }

    void CPU::set_flag(std::uint8_t flag, bool on) {
        if (on) {
            F |= flag;
        } else {
            F &= ~flag;
        }
        F &= 0xF0; // Ensure lower nibble of F is always 0
    }

    int CPU::step(Bus& bus) {
        //read the byte from the supplied bus at the current PC
        std::uint8_t opcode = bus.read(PC);
        PC++; 

        //identify the opcode and exec. instruction 

        //return the number of clock ticks the instruction took
        return 0;
    }

} // namespace gb