#pragma once

#include <pico/core/api.hpp>
#include <algorithm>
#include <array>
#include <cstddef>
#include <vector>

namespace pico::gui
{
enum class ListAction
{
    None,
    Add,
    Duplicate,
    Remove,
    Move
};

struct ListEdit
{
    ListAction action{};
    std::size_t index{};
    std::size_t destination{};

    bool reorder(auto& values) const
    {
        if (action != ListAction::Move || index >= values.size() || destination >= values.size() ||
            destination == index)
            return false;
        const auto item_offset = static_cast<std::ptrdiff_t>(index);
        const auto dest_offset = static_cast<std::ptrdiff_t>(destination);
        auto item = values.begin() + item_offset;
        if (destination < index)
            std::rotate(values.begin() + dest_offset, item, item + 1);
        else
            std::rotate(item, item + 1, values.begin() + dest_offset + 1);
        return true;
    }

    template <class T> bool apply(std::vector<T>& values) const
    {
        if (action == ListAction::Add)
        {
            values.emplace_back();
            return true;
        }
        if (index >= values.size())
            return false;
        auto item = values.begin() + static_cast<std::ptrdiff_t>(index);
        switch (action)
        {
        case ListAction::Duplicate:
            values.insert(item + 1, T(values[index]));
            return true;
        case ListAction::Remove:
            values.erase(item);
            return true;
        case ListAction::Move:
            return reorder(values);
        default:
            return false;
        }
    }
};

namespace detail
{
using ListCallback = void (*)(void*, std::size_t);
PICO_API ListEdit draw_list_editor(const char* label, std::size_t count, void* context, ListCallback draw,
                                   bool fixed_size);
}

inline ListEdit list_editor(const char* label, std::size_t count, auto&& draw, bool fixed_size = false)
{
    auto callback = [&](std::size_t index) { draw(index); };
    return detail::draw_list_editor(
        label, count, &callback,
        [](void* context, std::size_t index) { (*static_cast<decltype(callback)*>(context))(index); }, fixed_size);
}

template <class T, std::size_t N> bool list_editor(const char* label, std::array<T, N>& values, auto&& draw)
{
    return list_editor(label, N, [&](std::size_t index) { draw(index, values[index]); }, true).reorder(values);
}

template <class T> bool list_editor(const char* label, std::vector<T>& values, auto&& draw)
{
    return list_editor(label, values.size(), [&](std::size_t index) { draw(index, values[index]); }).apply(values);
}
}
