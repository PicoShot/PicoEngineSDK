#pragma once

#include <pico/input/input_settings.hpp>

#include <cstdint>

namespace pico::detail
{

struct InputContext
{
    std::uint64_t frame = 1;
    double time = 0.0;
    InputSettings settings;
};

}
