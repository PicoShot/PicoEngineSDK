#pragma once

#include <cstddef>
#include <string>

namespace pico
{

struct ShaderReloadFailure
{
    std::string shader;
    std::string message;
};

struct ShaderReloadReport
{
    std::size_t reloaded = 0;
    std::size_t rejected = 0;
};

}
