#pragma once

#include <pico/reflection/describe.hpp>

#include <cstdint>

namespace pico
{

enum class VolumeMode : std::uint8_t
{
    GLOBAL = 0,
    LOCAL_BOX = 1,
};

constexpr auto describe(reflect::TypeTag<VolumeMode>)
{
    return reflect::enumeration<VolumeMode>("VolumeMode",
                                            {{VolumeMode::GLOBAL, "Global"}, {VolumeMode::LOCAL_BOX, "Local Box"}});
}

}
