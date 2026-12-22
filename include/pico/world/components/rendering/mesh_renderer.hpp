#pragma once

#include <pico/graphics/material/material.hpp>
#include <pico/graphics/mesh/mesh.hpp>
#include <pico/reflection/describe.hpp>
#include <pico/world/components/component_categories.hpp>

namespace pico
{

struct MeshRenderer
{
    MeshRef mesh;
    MaterialRef material;
    bool enabled = true;
};

constexpr auto describe(reflect::TypeTag<MeshRenderer>)
{
    return reflect::type<MeshRenderer>("MeshRenderer",
                                       {.display_name = "Mesh Renderer", .category = component_categories::RENDERING},
                                       reflect::field<&MeshRenderer::enabled>("enabled"));
}

}
