#pragma once

#include <cstdint>
#include <string>
#include <vector>

namespace pico
{

struct ShaderReloadFailure
{
    std::string shader;
    std::string message;
};

struct ShaderReloadReport
{
    std::uint64_t revision = 0;
    std::vector<std::string> reloaded;
    std::vector<ShaderReloadFailure> rejected;
};

}
