#pragma once

#include <pico/world/entity.hpp>

#include <entt/container/dense_map.hpp>

#include <cstddef>
#include <cstdint>
#include <span>
#include <vector>

namespace pico::detail
{

struct TouchingShapes
{
    std::uint64_t first = 0;
    std::uint64_t second = 0;

    bool operator==(const TouchingShapes&) const = default;
};

struct TouchingEntities
{
    Entity first;
    Entity second;

    bool operator==(const TouchingEntities&) const = default;
};

class TouchTracker
{
public:
    void begin_step();
    void end_touch(const TouchingShapes& shapes);
    void begin_touch(const TouchingShapes& shapes, const TouchingEntities& entities);
    void finish_step();
    void clear();

    [[nodiscard]] std::span<const TouchingEntities> began() const noexcept { return began_; }
    [[nodiscard]] std::span<const TouchingEntities> ended() const noexcept { return ended_; }

private:
    struct PairHash
    {
        [[nodiscard]] std::size_t operator()(const TouchingShapes& shapes) const noexcept;
        [[nodiscard]] std::size_t operator()(const TouchingEntities& entities) const noexcept;
    };

    struct Touch
    {
        std::uint32_t shape_pairs = 0;
        bool reported = false;
    };

    entt::dense_map<TouchingShapes, TouchingEntities, PairHash> shapes_;
    entt::dense_map<TouchingEntities, Touch, PairHash> entities_;
    std::vector<TouchingEntities> changed_;
    std::vector<TouchingEntities> began_;
    std::vector<TouchingEntities> ended_;
};

}
