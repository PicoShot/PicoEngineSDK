#pragma once

#include <pico/graphics/terrain/detail/terrain_page_layout.hpp>

#include <cstddef>
#include <cstdint>
#include <vector>

namespace pico::detail
{

class TerrainPagePool
{
public:
    TerrainPagePool();

    [[nodiscard]] std::size_t free_count() const noexcept { return free_.size(); }
    [[nodiscard]] std::uint32_t take() noexcept;
    void give_back(std::uint32_t page);

private:
    std::vector<std::uint32_t> free_;
};

}
