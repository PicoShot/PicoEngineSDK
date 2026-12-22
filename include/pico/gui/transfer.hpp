#pragma once

#include <pico/core/api.hpp>
#include <pico/core/hash.hpp>
#include <span>
#include <string>
#include <type_traits>
#include <vector>
namespace pico::gui
{
enum class DropMark
{
    None,
    Outline,
    Above,
    Below
};

namespace detail
{
PICO_API bool begin_transfer(StringId kind, std::span<const std::byte> data, const char* icon);
PICO_API void end_transfer();
PICO_API bool inspect_transfer(StringId kind, std::span<std::byte> data);
PICO_API bool accept_transfer(StringId kind, std::span<std::byte> data, bool allowed, DropMark mark, float indent);
}
PICO_API bool receive_external_files(std::vector<std::string>& paths, bool allowed = true,
                                     DropMark mark = DropMark::Outline, float indent = 0.f);
[[nodiscard]] PICO_API bool dragging_external_files();

template <StringId Kind, class T>
    requires(std::is_trivially_copyable_v<T> && !std::is_pointer_v<T>)
struct Payload
{
    void source(const T& value, auto&& preview, const char* icon = nullptr) const
    {
        if (detail::begin_transfer(Kind, std::as_bytes(std::span(&value, 1)), icon))
        {
            preview();
            detail::end_transfer();
        }
    }
    bool inspect(T& value) const
    {
        return detail::inspect_transfer(Kind, std::as_writable_bytes(std::span(&value, 1)));
    }
    bool receive(T& value, bool allowed = true, DropMark mark = DropMark::Outline, float indent = 0.f) const
    {
        return detail::accept_transfer(Kind, std::as_writable_bytes(std::span(&value, 1)), allowed, mark, indent);
    }
};
}
