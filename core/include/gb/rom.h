#pragma once

#include <cstdint> 
#include <filesystem>
#include <vector>


namespace gb {

std::vector<std::uint8_t> load_rom(const std::filesystem::path& path);

} // namespace gb
