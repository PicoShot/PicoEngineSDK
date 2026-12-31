#pragma once

#include <pico/graphics/scene/detail/draw_batches.hpp>
#include <pico/graphics/scene/detail/material_users.hpp>
#include <pico/graphics/vegetation/detail/plant_piece.hpp>

#include <cstdint>
#include <span>
#include <vector>

namespace pico::detail
{

struct PlantPart
{
    PlantPiece piece;
    std::uint32_t batch = NO_BATCH;
    std::uint32_t planted = 0;
};

class PlantParts
{
public:
    [[nodiscard]] std::vector<std::uint32_t> add(std::vector<PlantPiece> pieces);
    void remove(std::span<const std::uint32_t> parts);

    [[nodiscard]] const PlantPart& part(std::uint32_t id) const noexcept { return parts_[id]; }
    [[nodiscard]] std::uint32_t object_flags(std::uint32_t id) const noexcept
    {
        return materials_.draw_state(id).object_flags & ~OBJECT_FLAG_ANIMATED_SURFACE;
    }

    void plant(DrawBatches& batches, std::span<const std::uint32_t> parts, std::uint32_t count);
    void unplant(DrawBatches& batches, std::span<const std::uint32_t> parts, std::uint32_t count);

    [[nodiscard]] std::span<const std::uint32_t> refresh(DrawBatches& batches,
                                                         std::span<const std::uint32_t> edited_materials);

private:
    [[nodiscard]] std::uint32_t add_part(PlantPiece piece);
    [[nodiscard]] std::uint32_t acquire_batch(DrawBatches& batches, std::uint32_t id) const;

    std::vector<PlantPart> parts_;
    std::vector<std::uint32_t> free_;
    std::vector<std::uint32_t> changed_;
    MaterialUsers materials_;
};

}
