#pragma once

#include <cstdint>

namespace pico
{

enum class JobLane : std::uint8_t
{
    FRAME,
    BACKGROUND,
};

}
