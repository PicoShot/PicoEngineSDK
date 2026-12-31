#pragma once

#include <pico/graphics/quality/graphics_options.hpp>
#include <pico/graphics/settings/render_settings_categories.hpp>
#include <pico/reflection/describe.hpp>

namespace pico
{

struct EffectQuality
{
    AmbientOcclusionQuality ambient_occlusion = AmbientOcclusionQuality::MEDIUM;
    IndirectLightQuality indirect_light = IndirectLightQuality::MEDIUM;
    ReflectionQuality reflections = ReflectionQuality::MEDIUM;
    CloudQuality clouds = CloudQuality::HIGH;
    ReflectionProbeSize max_reflection_probe_size = ReflectionProbeSize::SIZE_512;

    bool operator==(const EffectQuality&) const = default;
};

constexpr auto describe(reflect::TypeTag<EffectQuality>)
{
    return reflect::type<EffectQuality>(
        "EffectQuality", {.category = render_settings_categories::LIGHTING},
        reflect::field<&EffectQuality::ambient_occlusion>("ambient_occlusion"),
        reflect::field<&EffectQuality::indirect_light>("indirect_light"),
        reflect::field<&EffectQuality::reflections>("reflections"), reflect::field<&EffectQuality::clouds>("clouds"),
        reflect::field<&EffectQuality::max_reflection_probe_size>("max_reflection_probe_size"));
}

}
