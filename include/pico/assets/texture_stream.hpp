#pragma once

#include <pico/assets/asset_manager.hpp>
#include <pico/core/api.hpp>
#include <pico/graphics/texture/texture.hpp>
#include <pico/graphics/texture/streaming/texture_reservation.hpp>
#include <pico/graphics/texture/texture_asset.hpp>
#include <pico/graphics/texture/texture_layout.hpp>
#include <pico/graphics/texture/texture_upload.hpp>

#include <chrono>
#include <cstdint>
#include <map>
#include <memory>
#include <optional>
#include <string>

namespace pico
{

class TextureLibrary;

class TextureSlot
{
public:
    [[nodiscard]] bool finished() const noexcept { return finished_; }
    [[nodiscard]] const TextureRef& texture() const noexcept { return texture_; }

private:
    friend class TextureStream;
    bool finished_ = false;
    TextureRef texture_;
};

using TextureHandle = std::shared_ptr<const TextureSlot>;

class PICO_API TextureStream
{
public:
    static constexpr std::uint64_t UPLOAD_BYTES_PER_FRAME = 8ull * 1024 * 1024;
    static constexpr std::chrono::microseconds UPLOAD_TIME_PER_FRAME{1000};

    TextureStream(AssetManager& assets, TextureLibrary& textures) noexcept : assets_(assets), textures_(textures) {}

    TextureStream(const TextureStream&) = delete;
    TextureStream& operator=(const TextureStream&) = delete;

    [[nodiscard]] TextureHandle acquire(const AssetEntry& texture);
    [[nodiscard]] bool is_idle() const noexcept { return streamed_.empty(); }
    void update();

private:
    struct StreamedTexture
    {
        std::weak_ptr<TextureSlot> slot;
        JobFuture<Result<TextureLayout>> describing;
        JobFuture<Result<TextureAsset>> reading;
        TextureLayout layout;
        TextureReservation memory;
        std::optional<TextureUpload> upload;
    };

    void begin_load(const std::string& path, StreamedTexture& streamed);
    void read_described_textures();
    void begin_uploads();
    void advance_uploads();
    static void fail(const std::string& path, TextureSlot& slot, const Error& error);

    AssetManager& assets_;
    TextureLibrary& textures_;
    std::map<std::string, StreamedTexture> streamed_;
};

}
