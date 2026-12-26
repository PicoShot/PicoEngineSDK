#pragma once

#include <pico/core/api.hpp>
#include <pico/graphics/texture/streaming/texture_steps.hpp>

#include <cstddef>
#include <cstdint>
#include <span>
#include <vector>

namespace pico
{

struct PlannedTexture
{
    std::span<const TextureStep> steps;
    std::size_t finest = 0;
    std::size_t needed = 0;
    std::size_t loaded = 0;
    std::uint64_t last_seen = 0;
    std::size_t target = 0;
};

class PICO_API TextureMemoryPlanner
{
public:
    void plan(std::span<PlannedTexture> textures, std::uint64_t budget);

private:
    struct Candidate
    {
        std::size_t texture = 0;
        std::size_t lost_steps = 0;
        std::uint64_t saved_bytes = 0;
    };

    [[nodiscard]] static bool is_worse_to_blur(const Candidate& a, const Candidate& b) noexcept;
    void add_candidate(std::span<const PlannedTexture> textures, std::size_t index);
    [[nodiscard]] std::uint64_t blur_until_it_fits(std::span<PlannedTexture> textures, std::uint64_t bytes,
                                                   std::uint64_t budget);
    void keep_loaded_steps(std::span<PlannedTexture> textures, std::uint64_t spare_bytes);

    std::vector<Candidate> candidates_;
    std::vector<std::size_t> latest_first_;
};

}
