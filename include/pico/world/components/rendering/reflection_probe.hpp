#pragma once

#include <pico/assets/asset_ref.hpp>
#include <pico/graphics/quality/graphics_options.hpp>
#include <pico/graphics/reflection_probes/reflection_probe.hpp>
#include <pico/graphics/render_layers.hpp>
#include <pico/math/types.hpp>
#include <pico/reflection/describe.hpp>
#include <pico/world/components/component_categories.hpp>

#include <cstdint>

namespace pico
{

struct ReflectionProbe
{
    bool enabled = true;
    ReflectionProbeMode mode = ReflectionProbeMode::AUTO;
    Vec3 box_size{10.0f};
    float fade_distance = 0.5f;
    float intensity = 1.0f;
    ReflectionProbeSize picture_size = ReflectionProbeSize::SIZE_256;
    AssetRef<ReflectionPicture> baked;
    RenderLayerMask visible_layers = ALL_GAME_LAYERS;
    std::uint32_t refresh_count = 0;

    void refresh() noexcept { ++refresh_count; }
};

constexpr auto describe(reflect::TypeTag<ReflectionProbe>)
{
    using Probe = ReflectionProbe;
    return reflect::type<Probe>(
        "ReflectionProbe", {.display_name = "Reflection Probe", .category = component_categories::ENVIRONMENT},
        reflect::field<&Probe::enabled>("enabled"),
        reflect::field<&Probe::mode>(
            "mode", {.tooltip = "Auto follows changes in the light and nearby objects. On Start captures once when the "
                                "scene loads. Baked is captured in the editor and saved with the scene"}),
        reflect::field<&Probe::box_size>("box_size",
                                         {.display_range = {0.1f, 1000.0f},
                                          .display_step = 0.1f,
                                          .display_format = "%.2f m",
                                          .tooltip = "Match this to the walls of the room, so reflections line up"}),
        reflect::field<&Probe::fade_distance>("fade_distance",
                                              {.display_range = {0.0f, 50.0f},
                                               .display_step = 0.05f,
                                               .display_format = "%.2f m",
                                               .tooltip = "How far outside the box the reflections fade out"}),
        reflect::field<&Probe::intensity>("intensity", {.display_range = {0.0f, 10.0f}, .display_step = 0.01f}),
        reflect::field<&Probe::picture_size>("picture_size"),
        reflect::field<&Probe::visible_layers>(
            "visible_layers",
            {.render_layers = true, .tooltip = "Only objects in these layers show up in the reflections"}),
        reflect::field<&Probe::baked>(
            "baked", {.hidden = true, .shown_when = reflect::when("mode", ReflectionProbeMode::BAKED)}));
}

}
