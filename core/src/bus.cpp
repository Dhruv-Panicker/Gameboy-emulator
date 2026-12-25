#include "gb/bus.h"
#include <stdexcept>

//Read function
std::uint8_t gb::Bus::read(std::uint16_t address) const {
    //read from the bus at this address
    return memory[address];

}

void gb::Bus::write(std::uint16_t address, std::uint8_t value) {

    if (address < 0x8000) {
        //will come back to this will send writes to the cartridge
        return;
    }
    //write to the bus at this address
    memory[address] = value;
}

void gb::Bus::load_rom(std::span<const std::uint8_t> rom) {

    if (rom.empty()) {
        throw std::runtime_error("ROM is empty");
    }

    //check the size of the input ROM 
    if (rom.size() > rom_size) {
        throw std::runtime_error("ROM size exceeds memory size");
    }


    for (std::size_t i = 0; i < rom.size(); ++i) {
        memory[i] = rom[i];
    }
}