#include "gb/rom.h"
#include <fstream>
#include <stdexcept>

std::vector<std::uint8_t> gb::load_rom(const std::filesystem::path& path) {
    // open file in binary mode 
    std::ifstream file(path, std::ios::binary);

    if(!file) {
        throw std::runtime_error("Failed to open ROM file: " + path.string());
    }
    //find the size of the file 
    std::size_t size = static_cast<std::size_t>(std::filesystem::file_size(path));

    if (size == 0) {
        throw std::runtime_error("ROM file is empty: " + path.string());
    }

    std::vector<std::uint8_t> rom_buffer(size);
    file.read(reinterpret_cast<char*>(rom_buffer.data()), static_cast<std::streamsize>(size));

    if(!file) {
        throw std::runtime_error("Failed to read ROM file: " + path.string());
    }
    return rom_buffer;
}