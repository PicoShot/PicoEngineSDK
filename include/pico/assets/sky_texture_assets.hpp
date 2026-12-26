#pragma once

#include <pico/assets/texture_stream.hpp>
#include <pico/core/api.hpp>
#include <pico/graphics/sky/sky_texture_source.hpp>

#include <cstdint>
#include <filesystem>
#include <optional>
#include <vector>

namespace pico
{

class PICO_API SkyTextureAssets final : public SkyTextureSource
{
public:
    static constexpr std::uint32_t FRAMES_KEPT_UNUSED = 120;

    SkyTextureAssets(AssetManager& assets, TextureLibrary& textures) noexcept;
    ~SkyTextureAssets() override;

    SkyTextureAssets(const SkyTextureAssets&) = delete;
    SkyTextureAssets& operator=(const SkyTextureAssets&) = delete;

    [[nodiscard]] SkyTextures find(const SkyTextureRequest& request) override;
    void update();

private:
    using WriteTimes = std::vector<std::optional<std::filesystem::file_time_type>>;

    [[nodiscard]] WriteTimes write_times() const;
    void follow_request(const SkyTextureRequest& request);
    void follow_files();
    void start_loading();
    void finish_loading();
    void hide() noexcept;

    AssetManager& assets_;
    TextureStream stream_;
    SkyTextureRequest request_;
    std::vector<TextureHandle> loading_;
    SkyTextures shown_;
    WriteTimes written_;
    std::uint64_t catalog_revision_ = 0;
    std::uint32_t unused_frames_ = 0;
};

}
