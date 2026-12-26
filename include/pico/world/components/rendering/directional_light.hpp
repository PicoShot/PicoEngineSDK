#pragma once

#include <pico/graphics/light.hpp>
#include <pico/math/types.hpp>
#include <pico/reflection/describe.hpp>
#include <pico/world/components/component_categories.hpp>
#include <pico/world/components/rendering/light_field_hints.hpp>

namespace pico
{

struct DirectionalLight
{
    Vec3 color{1.0f, 1.0f, 1.0f};
    float intensity = 3.0f;
    bool enabled = true;
    bool cast_shadows = true;
    float shadow_distance = DEFAULT_SUN_SHADOW_DISTANCE;
    float angular_size = SUN_ANGULAR_SIZE;
    float shadow_depth_bias = DEFAULT_SHADOW_DEPTH_BIAS;
    float shadow_normal_bias = DEFAULT_SHADOW_NORMAL_BIAS;
};

constexpr auto describe(reflect::TypeTag<DirectionalLight>)
{
    return reflect::type<DirectionalLight>(
        "DirectionalLight",
        {.display_name = "Directional Light",
         .category = component_categories::LIGHTING,
         .removed_fields = light_field_hints::REMOVED_FIELDS},
        reflect::field<&DirectionalLight::enabled>("enabled"),
        reflect::field<&DirectionalLight::color>("color", light_field_hints::COLOR),
        reflect::field<&DirectionalLight::intensity>("intensity",
                                                     {.display_range = {0.0f, 50.0f}, .display_step = 0.05f}),
        reflect::field<&DirectionalLight::cast_shadows>("cast_shadows"),
        reflect::field<&DirectionalLight::shadow_distance>(
            "shadow_distance",
            {.display_range = {5.0f, 500.0f}, .display_step = 1.0f, .shown_when = reflect::when("cast_shadows")}),
        reflect::field<&DirectionalLight::angular_size>(
            "angular_size", {.display_range = {0.0f, 10.0f},
                             .display_step = 0.05f,
                             .display_format = "%.2f",
                             .angle_degrees = true,
                             .tooltip = "The width of the sun. Wider gives softer shadows and a bigger sun in the "
                                        "Atmosphere sky"}),
        reflect::field<&DirectionalLight::shadow_depth_bias>("shadow_depth_bias", light_field_hints::SHADOW_DEPTH_BIAS),
        reflect::field<&DirectionalLight::shadow_normal_bias>("shadow_normal_bias",
                                                              light_field_hints::SHADOW_NORMAL_BIAS));
}

}
