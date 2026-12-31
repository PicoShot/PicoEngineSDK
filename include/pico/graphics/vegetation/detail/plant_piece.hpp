#pragma once

#include <pico/graphics/detail/gpu_transform.hpp>
#include <pico/graphics/material/material.hpp>
#include <pico/graphics/mesh/mesh.hpp>

namespace pico::detail
{

struct PlantPiece
{
    MeshRef mesh;
    MaterialRef material;
    GpuTransform place;
};

}
