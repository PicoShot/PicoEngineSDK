#pragma once

#include <pico/core/api.hpp>
#include <pico/gui/core/types.hpp>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>

namespace pico::gui
{
struct StackedBarsLayer
{
    glm::vec4 color{1.f};
};

struct StackedBarsGuide
{
    float value = 0.f;
    const char* label = "";
};

struct StackedBarsOptions
{
    Length height{72};
    float scale = 1.f;
    std::size_t capacity = 0;
    std::uint64_t first_bar_number = 0;
    std::optional<std::size_t> selected{};
    std::span<const StackedBarsGuide> guides{};
};

struct StackedBarsEvents
{
    std::optional<std::size_t> hovered{};
    std::optional<std::size_t> pressed{};
};

PICO_API StackedBarsEvents stacked_bars(const char* id, std::span<const float> layer_values,
                                        std::span<const StackedBarsLayer> layers, StackedBarsOptions options = {});
}
