#pragma once

#include <cstdint>

namespace pico
{

enum class SceneId : std::uint32_t
{
    GAME = 0,
};

enum class SceneVisit : std::uint8_t
{
    FIRST,
    RETURN,
};

}
