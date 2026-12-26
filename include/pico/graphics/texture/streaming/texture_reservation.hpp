#pragma once

#include <pico/core/api.hpp>

#include <cstddef>
#include <cstdint>
#include <memory>
#include <span>
#include <vector>

namespace pico
{

struct ReservedTexture
{
    std::uint32_t first_mip = 0;
    std::uint64_t bytes = 0;
};

class PICO_API TextureReservation
{
public:
    TextureReservation() = default;
    TextureReservation(std::vector<ReservedTexture> textures, std::shared_ptr<std::uint64_t> reserved_bytes);
    ~TextureReservation();

    TextureReservation(TextureReservation&& other) noexcept;
    TextureReservation& operator=(TextureReservation&& other) noexcept;

    [[nodiscard]] std::span<const ReservedTexture> textures() const noexcept { return textures_; }
    void release_first(std::size_t count) noexcept;
    void release() noexcept { release_first(textures_.size()); }

private:
    std::vector<ReservedTexture> textures_;
    std::shared_ptr<std::uint64_t> reserved_bytes_;
    std::size_t released_ = 0;
};

}
