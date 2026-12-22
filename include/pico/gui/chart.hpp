#pragma once

#include <pico/core/api.hpp>
#include <pico/gui/core/types.hpp>
#include <cstddef>
#include <optional>
#include <span>

namespace pico::gui
{
struct ChartSeries
{
    const char* label = "";
    std::span<const float> values{};
    std::optional<glm::vec4> color{};
    int offset = 0;
    const char* unit = nullptr;
    bool visible = true;
};

struct ChartSync
{
    std::optional<float> cursor_t{};
    std::optional<std::size_t> sample_index{};
    int last_frame = -2;
    bool active = false;
};

struct ChartOptions
{
    glm::vec2 extent{-1.f, 148.f};
    const char* unit = "";
    std::optional<glm::vec2> range{};
    bool show_legend = true;
    bool interactive_legend = true;
    bool fill_area = true;
    ChartSync* sync = nullptr;
};

struct ChartResult
{
    bool hovered = false;
    bool synchronized = false;
    std::optional<std::size_t> sample_index{};
    float cursor_t = 0.f;

    constexpr operator bool() const noexcept { return hovered; }
};

PICO_API ChartResult multi_series_chart(const char* label, std::span<const ChartSeries> series,
                                        ChartOptions options = {});
}
