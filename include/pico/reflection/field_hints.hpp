#pragma once

#include <concepts>
#include <cstdint>
#include <span>
#include <string_view>
#include <type_traits>

namespace pico::reflect
{

inline constexpr std::int64_t MAX_CONDITION_VALUE = 63;

struct DisplayRange
{
    float min = 0.0f;
    float max = 0.0f;

    [[nodiscard]] constexpr bool bounded() const noexcept { return max > min; }
};

struct ShowCondition
{
    std::string_view field;
    std::uint64_t accepted_values = 0;

    [[nodiscard]] constexpr bool active() const noexcept { return !field.empty(); }
    [[nodiscard]] constexpr bool accepts(std::int64_t value) const noexcept
    {
        return value >= 0 && value <= MAX_CONDITION_VALUE && ((accepted_values >> value) & 1u) != 0;
    }
};

struct FieldHints
{
    std::string_view display_name;
    DisplayRange display_range;
    float display_step = 0.0f;
    float display_scale = 1.0f;
    const char* display_format = nullptr;
    bool color = false;
    bool angle_degrees = false;
    bool read_only = false;
    bool hidden = false;
    bool render_layers = false;
    ShowCondition shown_when;
    std::string_view former_name;
    std::string_view tooltip;
};

struct TypeHints
{
    std::string_view display_name;
    std::string_view category;
    std::string_view former_name;
    std::span<const std::string_view> removed_fields;
    bool remembered = false;
    bool remembered_with_transform = false;
};

namespace detail
{
[[nodiscard]] constexpr std::uint64_t condition_bit(std::int64_t value) noexcept
{
    return value >= 0 && value <= MAX_CONDITION_VALUE ? (std::uint64_t{1} << value) : 0;
}
}

[[nodiscard]] constexpr ShowCondition when(std::string_view bool_or_asset_field) noexcept
{
    return {bool_or_asset_field, detail::condition_bit(1)};
}

[[nodiscard]] constexpr ShowCondition when_not(std::string_view bool_or_asset_field) noexcept
{
    return {bool_or_asset_field, detail::condition_bit(0)};
}

template <class Enum, class... MoreEnums>
    requires std::is_enum_v<Enum> && (std::same_as<MoreEnums, Enum> && ...)
[[nodiscard]] constexpr ShowCondition when(std::string_view enum_field, Enum value, MoreEnums... more_values) noexcept
{
    return {enum_field, (detail::condition_bit(static_cast<std::int64_t>(value)) | ... |
                         detail::condition_bit(static_cast<std::int64_t>(more_values)))};
}

template <class Enum, class... MoreEnums>
    requires std::is_enum_v<Enum> && (std::same_as<MoreEnums, Enum> && ...)
[[nodiscard]] constexpr ShowCondition when_not(std::string_view enum_field, Enum value,
                                               MoreEnums... more_values) noexcept
{
    return {enum_field, ~when(enum_field, value, more_values...).accepted_values};
}

}
