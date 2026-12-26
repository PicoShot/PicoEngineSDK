#pragma once

#include <pico/core/api.hpp>

#include <array>
#include <cstdint>
#include <optional>
#include <span>
#include <vector>

namespace pico::detail
{

inline constexpr std::uint32_t TEXTURE_DETAIL_UNSEEN = ~0u;

class PICO_API TextureDetailHistory
{
public:
    static constexpr std::uint32_t WINDOW_FRAMES = 32;

    void add(std::span<const std::uint32_t> finest_by_slot);
    void forget(std::uint32_t slot) noexcept;
    void move(std::uint32_t from, std::uint32_t to, int added_mips);
    void clear() noexcept;

    [[nodiscard]] bool ready() const noexcept { return completed_windows_ > 0; }
    [[nodiscard]] std::optional<float> finest_lod(std::uint32_t slot) const noexcept;

private:
    std::array<std::vector<std::uint32_t>, 2> windows_;
    std::uint32_t frames_in_window_ = 0;
    std::uint32_t completed_windows_ = 0;
};

}
