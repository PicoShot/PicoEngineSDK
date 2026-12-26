#pragma once

#include <pico/assets/asset_id.hpp>
#include <pico/graphics/reflection_probes/reflection_picture.hpp>

#include <cstdint>

namespace pico
{

enum class PictureLoading : std::uint8_t
{
    IN_BACKGROUND,
    AT_ONCE,
};

class ReflectionPictureSource
{
public:
    virtual ~ReflectionPictureSource() = default;

    [[nodiscard]] virtual ReflectionPictureRef find(AssetId picture, PictureLoading loading) = 0;
};

}
