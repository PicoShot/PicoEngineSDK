#pragma once

#include <pico/core/api.hpp>
#include <pico/gui/core/types.hpp>

#include <glm/ext/vector_float2.hpp>

#include <optional>
#include <span>

namespace pico::gui
{

struct WaveformOptions
{
    Length height{96};
    float progress = 0.0f;
    std::optional<glm::vec2> marked_range{};
};

PICO_API std::optional<float> waveform(const char* id, std::span<const glm::vec2> peaks, WaveformOptions options = {});

}
