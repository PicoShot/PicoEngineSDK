#pragma once

#include <cstdint>
#include <string>

namespace pico
{

struct DirectoryEntry
{
    std::string name;
    bool is_directory = false;
    std::uint64_t size = 0;
};

}
