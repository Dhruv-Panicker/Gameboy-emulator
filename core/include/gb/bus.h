#pragma once

#include <array> 
#include <cstdint>
#include <span> 


namespace gb {

class Bus {
public: 
    //Read from the bus at the given address
    std::uint8_t read(std::uint16_t address) const;

    //write to the given address 
    void write(std::uint16_t address, std::uint8_t value);

    //Load the a games bytes into the bus memory
    void load_rom(std::span<const std::uint8_t> rom);

private: 
    //Memory for the bus  
    std::array<std::uint8_t, 0x10000> memory{};

    //Size of the memory
    static constexpr std::size_t memory_size = 0x10000;

    static constexpr std::size_t rom_size = 0x8000;

};

}  