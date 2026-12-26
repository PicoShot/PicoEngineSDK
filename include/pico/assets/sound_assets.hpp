#pragma once

#include <pico/assets/detail/editable_assets.hpp>
#include <pico/audio/sound_library.hpp>
#include <pico/core/api.hpp>
#include <pico/core/result.hpp>

#include <cstdint>
#include <map>

namespace pico
{

class AssetManager;
class FileSystem;

class PICO_API SoundAssets final : public SoundLibrary
{
public:
    SoundAssets(FileSystem& files, AssetManager& assets) noexcept;

    SoundAssets(const SoundAssets&) = delete;
    SoundAssets& operator=(const SoundAssets&) = delete;

    [[nodiscard]] AssetId id_of(const AssetKey& sound) const override;
    [[nodiscard]] const Sound* find(AssetId sound) override { return sounds_.find(sound); }
    [[nodiscard]] ClipLookup clip(AssetId clip) override;
    void preload_clip(AssetId clip) override;
    void release_scene_clips() override;
    void release_clips() override { clips_.clear(); }

    [[nodiscard]] Result<> update(AssetId sound, const Sound& values) { return sounds_.update(sound, values); }
    [[nodiscard]] Result<> save(AssetId sound) { return sounds_.save(sound); }

private:
    struct LoadedClip
    {
        JobFuture<Result<AudioClipHandle>> loading;
        ClipLookup lookup;
        std::uint64_t catalog_revision = 0;
        bool preloaded = false;
    };

    void start_loading(AssetId clip, LoadedClip& loaded);
    void finish_loading(AssetId clip, LoadedClip& loaded) const;

    AssetManager& assets_;
    detail::EditableAssets<Sound> sounds_;
    std::map<AssetId, LoadedClip> clips_;
};

}
