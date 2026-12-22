#pragma once

#include <pico/core/api.hpp>
#include <pico/input/input_control.hpp>
#include <pico/input/input_processor.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <span>
#include <string_view>
#include <vector>

namespace pico
{

enum class BindingType : std::uint8_t
{
    CONTROL,
    AXIS_1D,
    VECTOR_2D,
    MODIFIER,
};

struct BindingPart
{
    InputControl control;
    InputControl override_control;

    [[nodiscard]] InputControl effective() const noexcept
    {
        return override_control.valid() ? override_control : control;
    }
};

struct InputBinding
{
    static constexpr std::size_t MAX_PARTS = 4;

    BindingType type = BindingType::CONTROL;
    std::array<BindingPart, MAX_PARTS> slots{};
    std::uint8_t part_count = 0;
    std::vector<InputProcessor> processors;

    [[nodiscard]] std::span<const BindingPart> parts() const noexcept { return {slots.data(), part_count}; }
    [[nodiscard]] std::span<BindingPart> parts() noexcept { return {slots.data(), part_count}; }
    [[nodiscard]] PICO_API std::string_view part_name(std::size_t part) const noexcept;
    [[nodiscard]] PICO_API InputScheme scheme() const noexcept;
    [[nodiscard]] PICO_API bool uses_scheme(InputScheme scheme) const noexcept;
};

}
