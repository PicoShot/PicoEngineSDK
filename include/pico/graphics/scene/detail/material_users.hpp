#pragma once

#include <pico/graphics/scene/detail/material_draw_state.hpp>

#include <cstdint>
#include <limits>
#include <span>
#include <unordered_map>
#include <vector>

namespace pico::detail
{

class MaterialUsers
{
public:
    void assign(std::uint32_t object, const Material& material);
    void release(std::uint32_t object);

    [[nodiscard]] std::span<const std::uint32_t> refresh();

    [[nodiscard]] const MaterialDrawState& draw_state(std::uint32_t object) const noexcept
    {
        return entries_[places_[object].entry].state;
    }

private:
    static constexpr std::uint32_t NO_ENTRY = std::numeric_limits<std::uint32_t>::max();

    struct Entry
    {
        const Material* material = nullptr;
        std::uint64_t state_revision = 0;
        MaterialDrawState state;
        std::vector<std::uint32_t> objects;
    };

    struct Place
    {
        std::uint32_t entry = NO_ENTRY;
        std::uint32_t position = 0;
    };

    [[nodiscard]] std::uint32_t entry_for(const Material& material);
    static void resolve(Entry& entry) noexcept;

    std::vector<Entry> entries_;
    std::vector<std::uint32_t> free_;
    std::unordered_map<const Material*, std::uint32_t> lookup_;
    std::vector<Place> places_;
    std::vector<std::uint32_t> changed_objects_;
    std::uint64_t state_epoch_ = 0;
};

}
