#pragma once

#include <cstdint>

namespace pico
{

struct SoundHandle
{
    std::uint32_t index = 0;
    std::uint32_t generation = 0;

    explicit constexpr operator bool() const noexcept { return generation != 0; }
    bool operator==(const SoundHandle&) const = default;
};

}
