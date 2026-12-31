#pragma once

#include <cstdint>
#include <limits>

namespace pico::detail
{

struct TextureUse
{
    static constexpr std::uint32_t NO_SLOT = std::numeric_limits<std::uint32_t>::max();

    std::uint32_t slot = NO_SLOT;
    std::uint32_t position = 0;
};

}
