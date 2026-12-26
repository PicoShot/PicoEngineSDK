#pragma once

#include <pico/graphics/light.hpp>
#include <pico/math/types.hpp>
#include <pico/reflection/describe.hpp>
#include <pico/world/components/component_categories.hpp>
#include <pico/world/components/rendering/light_field_hints.hpp>

namespace pico
{

struct SpotLight
{
    Vec3 color{1.0f, 1.0f, 1.0f};
    float intensity = 30.0f;
    float range = 15.0f;
    float inner_cone_angle = 0.34906585f;
    float outer_cone_angle = 0.61086524f;
    bool enabled = true;
    bool cast_shadows = false;
    float shadow_depth_bias = DEFAULT_SHADOW_DEPTH_BIAS;
    float shadow_normal_bias = DEFAULT_SHADOW_NORMAL_BIAS;
};

constexpr auto describe(reflect::TypeTag<SpotLight>)
{
    return reflect::type<SpotLight>(
        "SpotLight",
        {.display_name = "Spot Light",
         .category = component_categories::LIGHTING,
         .removed_fields = light_field_hints::REMOVED_FIELDS},
        reflect::field<&SpotLight::enabled>("enabled"),
        reflect::field<&SpotLight::color>("color", light_field_hints::COLOR),
        reflect::field<&SpotLight::intensity>("intensity", light_field_hints::LOCAL_INTENSITY),
        reflect::field<&SpotLight::range>("range", light_field_hints::RANGE),
        reflect::field<&SpotLight::inner_cone_angle>(
            "inner_cone_angle", {.display_name = "Inner Cone", .display_range = {1.0f, 85.0f}, .angle_degrees = true}),
        reflect::field<&SpotLight::outer_cone_angle>(
            "outer_cone_angle", {.display_name = "Outer Cone", .display_range = {1.0f, 89.0f}, .angle_degrees = true}),
        reflect::field<&SpotLight::cast_shadows>("cast_shadows"),
        reflect::field<&SpotLight::shadow_depth_bias>("shadow_depth_bias", light_field_hints::SHADOW_DEPTH_BIAS),
        reflect::field<&SpotLight::shadow_normal_bias>("shadow_normal_bias", light_field_hints::SHADOW_NORMAL_BIAS));
}

}
