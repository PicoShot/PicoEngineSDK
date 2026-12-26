#pragma once

#include <pico/core/api.hpp>
#include <pico/graphics/quality/graphics_options.hpp>
#include <pico/graphics/texture/streaming/texture_budget.hpp>
#include <pico/graphics/texture/streaming/texture_memory_plan.hpp>
#include <pico/graphics/texture/streaming/texture_reservation.hpp>
#include <pico/graphics/texture/texture.hpp>

#include <cstddef>
#include <cstdint>
#include <memory>
#include <optional>
#include <span>
#include <vector>

namespace pico
{

namespace detail
{
class RenderDevice;
class TextureDetailHistory;
}

struct TextureStreamingSettings
{
    bool enabled = true;
    float maximum_share_of_card = 1.0f;
    std::optional<std::uint64_t> maximum_bytes;
};

struct TextureMemoryStats
{
    std::uint64_t budget_bytes = 0;
    std::uint64_t loaded_bytes = 0;
    std::uint64_t needed_bytes = 0;
    std::uint64_t reserved_bytes = 0;
    std::size_t texture_count = 0;
    std::size_t blurred_count = 0;
};

struct TextureSizeChange
{
    std::weak_ptr<const Texture> texture;
    std::uint32_t first_mip = 0;
    std::uint64_t changed_bytes = 0;
    std::size_t changed_steps = 0;
};

class PICO_API TextureMemory
{
public:
    void set_settings(const TextureStreamingSettings& settings) noexcept { settings_ = settings; }
    [[nodiscard]] const TextureStreamingSettings& settings() const noexcept { return settings_; }

    void set_maximum_size(TextureSize size) noexcept { maximum_size_ = size; }
    [[nodiscard]] TextureSize maximum_size() const noexcept { return maximum_size_; }

    void track(const TextureRef& texture);
    void keep_loaded_size(const Texture& texture) noexcept;
    void update(const detail::RenderDevice& device, const detail::TextureDetailHistory& detail);

    [[nodiscard]] TextureReservation reserve(std::span<const TextureLayout* const> layouts);
    [[nodiscard]] bool can_grow_by(std::uint64_t bytes) const noexcept;
    void add_resized(std::int64_t changed_bytes) noexcept;

    [[nodiscard]] bool needs_detail_reports() const noexcept { return settings_.enabled && !tracked_.empty(); }
    [[nodiscard]] std::span<const TextureSizeChange> shrinking() const noexcept { return shrinking_; }
    [[nodiscard]] std::span<const TextureSizeChange> growing() const noexcept { return growing_; }
    [[nodiscard]] TextureMemoryStats stats() const noexcept;

private:
    struct TrackedTexture
    {
        std::weak_ptr<const Texture> texture;
        std::vector<TextureStep> steps;
        std::uint64_t last_seen = 0;
        std::uint64_t loaded_since = 0;
        bool keeps_loaded_size = false;
    };

    [[nodiscard]] std::uint64_t budget_bytes() const noexcept;
    void plan(const detail::TextureDetailHistory& detail);
    void describe_textures(const detail::TextureDetailHistory& detail);
    [[nodiscard]] PlannedTexture describe(TrackedTexture& tracked, const Texture& texture,
                                          const detail::TextureDetailHistory& detail) const;
    [[nodiscard]] bool awaits_first_view(const TrackedTexture& tracked) const noexcept;
    void measure_plan() noexcept;
    void list_changes();

    TextureStreamingSettings settings_;
    TextureSize maximum_size_ = TextureSize::UNLIMITED;
    TextureBudget budget_;
    TextureMemoryPlanner planner_;
    std::vector<TrackedTexture> tracked_;
    std::vector<PlannedTexture> planned_;
    std::vector<TextureSizeChange> shrinking_;
    std::vector<TextureSizeChange> growing_;
    std::shared_ptr<std::uint64_t> reserved_bytes_ = std::make_shared<std::uint64_t>(0);
    std::uint64_t loaded_bytes_ = 0;
    std::uint64_t needed_bytes_ = 0;
    std::uint64_t claimed_bytes_ = 0;
    std::size_t blurred_count_ = 0;
    std::uint64_t frame_ = 0;
};

}
