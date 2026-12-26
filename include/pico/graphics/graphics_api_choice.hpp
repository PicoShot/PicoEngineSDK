#pragma once

#include <pico/core/api.hpp>
#include <pico/graphics/graphics_api.hpp>

#include <optional>
#include <vector>

namespace pico
{

[[nodiscard]] PICO_API std::vector<GraphicsApi> graphics_apis_to_try(std::optional<GraphicsApi> requested);

}
