#pragma once

#include <pico/core/api.hpp>
#include <pico/graphics/shapes/detail/gpu_shapes.hpp>

#include <array>
#include <cstdint>
#include <vector>

namespace pico::detail
{

struct TemplateRange
{
    std::uint32_t first = 0;
    std::uint32_t count = 0;
};

struct WireTemplates
{
    std::vector<GpuWireSegment> segments;
    std::array<TemplateRange, WIRE_SHAPE_COUNT> ranges;
};

struct SolidTemplates
{
    std::vector<GpuSolidVertex> vertices;
    std::array<TemplateRange, SOLID_SHAPE_COUNT> ranges;
};

[[nodiscard]] PICO_API WireTemplates build_wire_templates();
[[nodiscard]] PICO_API SolidTemplates build_solid_templates();

}
