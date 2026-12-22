#pragma once

#include <pico/graphics/camera.hpp>
#include <pico/reflection/describe.hpp>
#include <pico/world/components/component_categories.hpp>

namespace pico
{

struct CameraComponent
{
    Camera camera;
    bool enabled = true;
    int priority = 0;
};

constexpr auto describe(reflect::TypeTag<CameraComponent>)
{
    return reflect::type<CameraComponent>(
        "CameraComponent", {.display_name = "Camera", .category = component_categories::RENDERING},
        reflect::field<&CameraComponent::enabled>("enabled"), reflect::field<&CameraComponent::priority>("priority"),
        reflect::field<&CameraComponent::camera>("camera"));
}

}
