#pragma once

#include <array> 
#include <cstdint>
#include <span> 
#include "bus.h"

namespace gb {

class CPU {

public: 
    //registers
    std::uint8_t A;
    std::uint8_t B;
    std::uint8_t C;
    std::uint8_t D;
    std::uint8_t E;
    std::uint8_t F;
    std::uint8_t H;
    std::uint8_t L;

    std::uint16_t PC; // Program Counter
    std::uint16_t SP; // Stack Pointer

    //16 bit registers
    std::uint16_t AF; // Accumulator & Flags
    std::uint16_t BC;
    std::uint16_t DE;
    std::uint16_t HL;

    //F is an 8 bit regitser with 8 switches 
    //The F flag register is 1011 0000 so when these hexed masked values are 
    // And these will switch that respective flag on or off in the F register.
    static constexpr std::uint8_t FLAG_Z = 0x80; // Zero Flag
    static constexpr std::uint8_t FLAG_N = 0x40; // Subtract Flag
    static constexpr std::uint8_t FLAG_H = 0x20; // Half Carry Flag
    static constexpr std::uint8_t FLAG_C = 0x10; // Carry Flag

    bool get_flag(std::uint8_t flag) const; 
    void set_flag(std::uint8_t flag, bool on);
    //Set to the starting register values
    void reset(); 
    int step(Bus& bus); 
    
    
    
private: 
   //registers only no bus member  

};

} // namespace gb