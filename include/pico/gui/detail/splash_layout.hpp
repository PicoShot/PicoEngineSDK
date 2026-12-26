#pragma once

#include <pico/core/api.hpp>

#include <glm/vec2.hpp>

namespace pico::gui::detail
{

struct SplashBox
{
    glm::vec2 min{0.0f};
    glm::vec2 max{0.0f};
};

[[nodiscard]] PICO_API SplashBox splash_logo_box(const SplashBox& area, glm::vec2 image) noexcept;
[[nodiscard]] PICO_API SplashBox splash_fill_uv(const SplashBox& area, glm::vec2 image) noexcept;
[[nodiscard]] PICO_API SplashBox splash_progress_box(const SplashBox& area) noexcept;

}
