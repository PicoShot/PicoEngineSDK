#pragma once

#include <pico/graphics/quality/graphics_options.hpp>
#include <pico/graphics/reflection_probes/reflection_picture.hpp>
#include <pico/graphics/render_layers.hpp>
#include <pico/math/types.hpp>
#include <pico/reflection/describe.hpp>

#include <cstdint>

namespace pico
{

enum class ReflectionProbeMode : std::uint8_t
{
    AUTO = 0,
    ON_START = 1,
    BAKED = 2,
};

struct ReflectionProbeDesc
{
    std::uint64_t id = 0;
    Vec3 position{0.0f};
    Quat rotation{1.0f, 0.0f, 0.0f, 0.0f};
    Vec3 box_size{10.0f};
    float fade_distance = 0.5f;
    float intensity = 1.0f;
    ReflectionProbeMode mode = ReflectionProbeMode::AUTO;
    ReflectionProbeSize picture_size = ReflectionProbeSize::SIZE_256;
    RenderLayerMask visible_layers = ALL_GAME_LAYERS;
    std::uint32_t refresh_count = 0;
    ReflectionPictureRef baked;
};

constexpr auto describe(reflect::TypeTag<ReflectionProbeMode>)
{
    return reflect::enumeration<ReflectionProbeMode>("ReflectionProbeMode",
                                                     {{ReflectionProbeMode::AUTO, "Auto"},
                                                      {ReflectionProbeMode::ON_START, "On Start"},
                                                      {ReflectionProbeMode::BAKED, "Baked"}});
}

}
