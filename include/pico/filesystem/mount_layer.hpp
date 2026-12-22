#pragma once

#include <cstdint>

namespace pico
{

enum class MountLayer : std::uint8_t
{
    SOURCE,
    COOKED
};

}
