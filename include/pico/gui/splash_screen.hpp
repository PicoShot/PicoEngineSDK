#pragma once

#include <pico/core/api.hpp>
#include <pico/gui/image_ref.hpp>

#include <glm/vec3.hpp>

#include <optional>

namespace pico::gui
{

struct SplashScreen
{
    ImageRef image;
    const char* title = "";
    bool fill_window = false;
    glm::vec3 background{0.0f};
    std::optional<float> progress;
    float opacity = 1.0f;
};

PICO_API void splash_screen(const SplashScreen& splash);
PICO_API void splash_screen_preview(const SplashScreen& splash);

}
