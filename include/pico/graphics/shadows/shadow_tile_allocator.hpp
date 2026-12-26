#pragma once

#include <pico/core/api.hpp>
#include <pico/core/geometry.hpp>

#include <array>
#include <cstdint>
#include <optional>

namespace pico::detail
{

inline constexpr std::uint32_t MIN_SHADOW_TILE_SIZE = 128;

class ShadowTileAllocator
{
public:
    static constexpr std::uint32_t MAX_ATLAS_SIZE = 8192;

    PICO_API explicit ShadowTileAllocator(std::uint32_t atlas_size) noexcept;

    [[nodiscard]] PICO_API std::optional<Rect> allocate(std::uint32_t size) noexcept;
    PICO_API void release(const Rect& tile) noexcept;
    PICO_API void clear() noexcept;

    [[nodiscard]] std::uint32_t atlas_size() const noexcept { return atlas_size_; }

private:
    static constexpr std::uint32_t MAX_UNITS =
        (MAX_ATLAS_SIZE / MIN_SHADOW_TILE_SIZE) * (MAX_ATLAS_SIZE / MIN_SHADOW_TILE_SIZE);

    void mark(std::uint32_t first, std::uint32_t units, bool used) noexcept;
    [[nodiscard]] bool is_free(std::uint32_t first, std::uint32_t units) const noexcept;

    std::uint32_t atlas_size_ = 0;
    std::uint32_t unit_count_ = 0;
    std::array<std::uint64_t, MAX_UNITS / 64> used_{};
};

}
