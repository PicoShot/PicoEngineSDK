#pragma once

#include <pico/core/api.hpp>
#include <pico/gui/core/types.hpp>
#include <pico/gui/drawing.hpp>
#include <cstdint>
#include <optional>
#include <span>

namespace pico::gui
{
enum class HistogramScale
{
    Linear,
    Logarithmic
};

struct HistogramMarker
{
    float value = 0.f;
    std::uint32_t color = rgba(255, 210, 64, 220);
    float thickness = 1.5f;
    const char* label = nullptr;
};

struct HistogramTick
{
    float value = 0.f;
    const char* label = nullptr;
};

struct HistogramPercentileBands
{
    bool enabled = false;
    float low = 0.f;
    float high = 1.f;
    std::uint32_t low_color = rgba(72, 92, 128, 165);
    std::uint32_t mid_color = rgba(82, 196, 255, 225);
    std::uint32_t high_color = rgba(235, 138, 62, 185);
};

struct HistogramOptions
{
    glm::vec2 domain{0.f, 1.f};
    Length height{80};
    HistogramScale scale = HistogramScale::Logarithmic;
    std::uint32_t bar_color = rgba(82, 196, 255, 225);
    HistogramPercentileBands percentiles{};
    std::span<const HistogramMarker> markers{};
    std::span<const HistogramTick> ticks{};
    const char* unit = nullptr;
};

PICO_API std::optional<std::size_t> histogram(const char* id, std::span<const std::uint32_t> bins,
                                              HistogramOptions options = {});
PICO_API std::optional<std::size_t> histogram(const char* id, std::span<const float> bins,
                                              HistogramOptions options = {});
}
