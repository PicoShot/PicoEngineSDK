#pragma once

#include <pico/graphics/light.hpp>
#include <pico/math/types.hpp>
#include <pico/reflection/describe.hpp>
#include <pico/world/components/component_categories.hpp>
#include <pico/world/components/rendering/light_field_hints.hpp>

namespace pico
{

struct PointLight
{
    Vec3 color{1.0f, 1.0f, 1.0f};
    float intensity = 20.0f;
    float range = 10.0f;
    bool enabled = true;
    bool cast_shadows = false;
    float shadow_depth_bias = DEFAULT_SHADOW_DEPTH_BIAS;
    float shadow_normal_bias = DEFAULT_SHADOW_NORMAL_BIAS;
};

constexpr auto describe(reflect::TypeTag<PointLight>)
{
    return reflect::type<PointLight>(
        "PointLight",
        {.display_name = "Point Light",
         .category = component_categories::LIGHTING,
         .removed_fields = light_field_hints::REMOVED_FIELDS},
        reflect::field<&PointLight::enabled>("enabled"),
        reflect::field<&PointLight::color>("color", light_field_hints::COLOR),
        reflect::field<&PointLight::intensity>("intensity", light_field_hints::LOCAL_INTENSITY),
        reflect::field<&PointLight::range>("range", light_field_hints::RANGE),
        reflect::field<&PointLight::cast_shadows>("cast_shadows"),
        reflect::field<&PointLight::shadow_depth_bias>("shadow_depth_bias", light_field_hints::SHADOW_DEPTH_BIAS),
        reflect::field<&PointLight::shadow_normal_bias>("shadow_normal_bias", light_field_hints::SHADOW_NORMAL_BIAS));
}

}
