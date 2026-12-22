#pragma once

#include <pico/core/api.hpp>
#include <pico/gui/core/types.hpp>
#include <functional>
#include <ranges>
#include <span>
#include <string>
#include <type_traits>

namespace pico::gui
{
namespace detail
{
PICO_API Interaction selection_field(const char* label, bool& value, bool mixed);
PICO_API Interaction selection_field(const char* label, std::string& value, bool mixed);
PICO_API Interaction selection_field(const char* label, int& value, bool mixed);
PICO_API Interaction selection_field(const char* label, float& value, bool mixed);
PICO_API Interaction selection_vector(const char* label, float* values, int count, unsigned mixed, unsigned& changed);
PICO_API Interaction selection_dropdown(const char* label, int& value, bool mixed, std::span<const char* const> items);

Interaction edit_selection(auto& selection, auto project, auto draw)
{
    auto first = std::ranges::begin(selection);
    if (first == std::ranges::end(selection))
        return {};
    auto& value = std::invoke(project, *first);
    bool mixed = false;
    for (auto&& object : selection)
        if (std::invoke(project, object) != value)
        {
            mixed = true;
            break;
        }
    auto state = draw(value, mixed);
    if (state.changed())
        for (auto&& object : selection)
            std::invoke(project, object) = value;
    return state;
}

Interaction edit_vector_selection(const char* label, auto& selection, auto project)
{
    auto first = std::ranges::begin(selection);
    if (first == std::ranges::end(selection))
        return {};
    auto& value = std::invoke(project, *first);
    const int count = value.length();
    unsigned mixed = 0, changed = 0;
    for (auto&& object : selection)
    {
        auto& other = std::invoke(project, object);
        for (int axis = 0; axis < count; ++axis)
            if (value[axis] != other[axis])
                mixed |= 1u << axis;
    }
    auto state = selection_vector(label, &value.x, count, mixed, changed);
    if (changed)
        for (auto&& object : selection)
            for (int axis = 0; axis < count; ++axis)
                if (changed & (1u << axis))
                    std::invoke(project, object)[axis] = value[axis];
    return state;
}
}

template <std::ranges::forward_range Range, class Projection = std::identity>
Interaction mixed_property(const char* label, Range&& selection, Projection project = {})
{
    using T = std::remove_cvref_t<std::invoke_result_t<Projection&, std::ranges::range_reference_t<Range>>>;
    if constexpr (std::is_same_v<T, glm::vec2> || std::is_same_v<T, glm::vec3> || std::is_same_v<T, glm::vec4>)
        return detail::edit_vector_selection(label, selection, project);
    else
        return detail::edit_selection(selection, project, [label](auto& value, bool mixed)
                                      { return detail::selection_field(label, value, mixed); });
}

template <std::ranges::forward_range Range, class Projection = std::identity>
Interaction mixed_dropdown(const char* label, Range&& selection, std::span<const char* const> items,
                           Projection project = {})
{
    return detail::edit_selection(selection, project, [&](int& value, bool mixed)
                                  { return detail::selection_dropdown(label, value, mixed, items); });
}
}
