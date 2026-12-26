#pragma once

#include <pico/core/api.hpp>
#include <pico/core/result.hpp>
#include <pico/core/time_budget.hpp>
#include <pico/graphics/texture/texture.hpp>
#include <pico/graphics/texture/texture_asset.hpp>
#include <pico/graphics/texture/texture_resize.hpp>
#include <pico/jobs/job_system.hpp>

#include <cstddef>
#include <cstdint>
#include <memory>
#include <optional>
#include <vector>

namespace pico
{

class AssetManager;
class TextureLibrary;
class TextureMemory;
struct TextureSizeChange;

class PICO_API TextureStreamer
{
public:
    static constexpr std::uint64_t UPLOAD_BYTES_PER_FRAME = 8ull * 1024 * 1024;
    static constexpr std::uint64_t MAX_WAITING_BYTES = 32ull * 1024 * 1024;
    static constexpr std::size_t MAX_ACTIVE_CHANGES = 32;

    TextureStreamer(AssetManager& assets, TextureLibrary& textures) noexcept;

    TextureStreamer(const TextureStreamer&) = delete;
    TextureStreamer& operator=(const TextureStreamer&) = delete;

    void update();
    [[nodiscard]] std::size_t active_changes() const noexcept { return active_.size(); }

private:
    struct ActiveChange
    {
        std::weak_ptr<const Texture> texture;
        std::uint32_t first_mip = 0;
        std::int64_t changed_bytes = 0;
        JobFuture<Result<TextureAsset>> reading;
        std::optional<TextureResize> resize;
        bool created = false;
        bool finished = false;
    };

    [[nodiscard]] bool is_changing(const Texture& texture) const noexcept;
    [[nodiscard]] std::uint64_t growing_bytes() const noexcept;
    void begin_shrinking();
    void begin_growing();
    [[nodiscard]] JobFuture<Result<TextureAsset>> read_sharper_mips(const Texture& texture, std::uint32_t first_mip);
    void receive_mips();
    void begin_resize(ActiveChange& change, TextureAsset sharper_mips);
    void advance_resizes();
    void give_up(ActiveChange& change, const Error& error);

    AssetManager& assets_;
    TextureLibrary& textures_;
    TextureMemory& memory_;
    std::vector<ActiveChange> active_;
};

}
