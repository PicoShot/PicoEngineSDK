#pragma once

#include <pico/core/api.hpp>
#include <pico/gui/core/types.hpp>
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>

namespace pico::gui
{
struct RangeSpan
{
    float start = 0.f;
    float end = 1.f;
    std::optional<std::uint32_t> color{};
    const char* label = nullptr;
};

struct RangeBarOptions
{
    glm::vec2 domain{0.f, 1.f};
    Length width{};
    Length height{};
    std::uint32_t steps = 0;
    std::optional<std::uint32_t> track_color{};
    std::optional<std::uint32_t> hover_color{};
    bool show_ticks = false;
    const char* label = nullptr;
};

struct RangeBarHover
{
    bool hovered = false;
    float value = 0.f;
    std::uint32_t step = 0;
    std::optional<std::size_t> span_index{};

    constexpr operator bool() const noexcept { return hovered; }
};

PICO_API RangeBarHover range_bar(std::span<const RangeSpan> spans, RangeBarOptions options = {});

inline RangeBarHover range_bar(float start, float end, RangeBarOptions options = {})
{
    const RangeSpan span{start, end};
    return range_bar(std::span<const RangeSpan>(&span, 1), options);
}

inline RangeBarHover range_bar(std::uint32_t first, std::uint32_t last, std::uint32_t count,
                               RangeBarOptions options = {})
{
    if (count == 0)
        return {};
    options.domain = {0.f, static_cast<float>(count)};
    options.steps = count;
    const std::uint32_t lo = std::min(first, last);
    const std::uint32_t hi = std::max(first, last);
    const RangeSpan span{static_cast<float>(lo), static_cast<float>(hi + 1u)};
    return range_bar(std::span<const RangeSpan>(&span, 1), options);
}
}
