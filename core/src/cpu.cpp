#include "gb/cpu.h"


bool gb::CPU::get_flag(std::uint8_t flag) const {
    return (F & flag) != 0;
}

void gb::CPU::set_flag(std::uint8_t flag, bool on) {
    if (on) {
        F |= flag;
    } else {
        F &= ~flag;
    }
}

void gb::CPU::reset() {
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
    AF = 0x01B0;
    BC = 0x0013;
    DE = 0x00D8;
    HL = 0x014D;
}

int gb::CPU::step(Bus& bus) {
    //read the byte from the supplied bus at the current PC
    std::uint8_t opcode = bus.read(PC);
    PC++; 

    //identify the opcode and exec. instruction 

    //return the number of clock ticks the instruction took
    return 0;
}