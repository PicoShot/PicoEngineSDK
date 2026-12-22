#pragma once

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
    float shadow_distance = 80.0f;
    float shadow_bias = 0.0005f;
    float shadow_normal_bias = 1.5f;
};

constexpr auto describe(reflect::TypeTag<DirectionalLight>)
{
    return reflect::type<DirectionalLight>(
        "DirectionalLight", {.display_name = "Directional Light", .category = component_categories::LIGHTING},
        reflect::field<&DirectionalLight::enabled>("enabled"),
        reflect::field<&DirectionalLight::color>("color", light_field_hints::COLOR),
        reflect::field<&DirectionalLight::intensity>("intensity",
                                                     {.display_range = {0.0f, 50.0f}, .display_step = 0.05f}),
        reflect::field<&DirectionalLight::cast_shadows>("cast_shadows"),
        reflect::field<&DirectionalLight::shadow_distance>(
            "shadow_distance",
            {.display_range = {5.0f, 500.0f}, .display_step = 1.0f, .shown_when = reflect::when("cast_shadows")}),
        reflect::field<&DirectionalLight::shadow_bias>("shadow_bias", light_field_hints::SHADOW_DEPTH_BIAS),
        reflect::field<&DirectionalLight::shadow_normal_bias>("shadow_normal_bias",
                                                              light_field_hints::SHADOW_NORMAL_BIAS));
}

}
