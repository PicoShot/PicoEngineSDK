#pragma once

#include <pico/core/api.hpp>
#include <pico/graphics/camera.hpp>
#include <pico/math/types.hpp>

#include <cstdint>

namespace pico::detail
{

[[nodiscard]] PICO_API Camera probe_face_camera(const Vec3& position, std::uint32_t face) noexcept;

}
