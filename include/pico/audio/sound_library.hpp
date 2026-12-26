#pragma once

#include <pico/assets/asset_id.hpp>
#include <pico/assets/asset_key.hpp>
#include <pico/assets/asset_manager.hpp>
#include <pico/audio/audio_clip.hpp>
#include <pico/audio/sound.hpp>

#include <cstdint>
#include <optional>

namespace pico
{

using AudioClipHandle = AssetHandle<AudioClip>;

enum class ClipState : std::uint8_t
{
    LOADING,
    READY,
    FAILED,
};

struct ClipLookup
{
    ClipState state = ClipState::LOADING;
    std::optional<AudioClipHandle> handle;
};

class SoundLibrary
{
public:
    virtual ~SoundLibrary() = default;

    [[nodiscard]] virtual AssetId id_of(const AssetKey& sound) const = 0;
    [[nodiscard]] virtual const Sound* find(AssetId sound) = 0;
    [[nodiscard]] virtual ClipLookup clip(AssetId clip) = 0;
    virtual void preload_clip(AssetId clip) = 0;
    virtual void release_scene_clips() = 0;
    virtual void release_clips() = 0;
};

}
