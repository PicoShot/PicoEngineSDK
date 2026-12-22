#pragma once

#include <pico/core/api.hpp>
#include <pico/gui/core/types.hpp>
#include <pico/gui/image_ref.hpp>
#include <string>
#include <string_view>

namespace pico
{
namespace gui
{
enum class RenameResult;
enum class RenameSelection;
struct ThumbnailOptions
{
    const char* icon = nullptr;
    ImageRef texture{};
    bool selected = false;
    bool disabled = false;
    RenameSelection rename_selection{};
};

struct ThumbnailSlot
{
    float size;
    PICO_API Interaction draw(std::string_view key, std::string_view label, ThumbnailOptions options = {}) const;
    PICO_API RenameResult rename(std::string_view key, std::string& draft, bool request_focus,
                                 ThumbnailOptions options = {}) const;
};

namespace detail
{
using ThumbnailCallback = void (*)(void*, std::size_t, ThumbnailSlot);
PICO_API void draw_thumbnail_grid(const char* id, std::size_t count, float size, void* context, ThumbnailCallback draw);
}

inline void thumbnail_grid(const char* id, std::size_t count, float size, auto&& draw)
{
    auto callback = [&](std::size_t index, ThumbnailSlot slot) { draw(index, slot); };
    detail::draw_thumbnail_grid(id, count, size, &callback, [](void* context, std::size_t index, ThumbnailSlot slot)
                                { (*static_cast<decltype(callback)*>(context))(index, slot); });
}
}
}
