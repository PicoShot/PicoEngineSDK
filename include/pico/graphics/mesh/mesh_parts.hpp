#pragma once

#include <pico/core/api.hpp>
#include <pico/graphics/mesh/packed_vertex.hpp>

namespace pico
{

[[nodiscard]] PICO_API bool has_valid_parts(const PackedMesh& mesh) noexcept;

}
