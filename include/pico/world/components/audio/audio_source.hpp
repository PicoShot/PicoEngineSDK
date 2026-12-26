#pragma once

#include <pico/assets/asset_ref.hpp>
#include <pico/reflection/describe.hpp>
#include <pico/world/components/component_categories.hpp>

namespace pico
{

struct AudioSource
{
    AssetRef<Sound> sound;
    bool enabled = true;
    bool play_on_start = true;
    float volume = 1.0f;
    float pitch = 1.0f;
};

constexpr auto describe(reflect::TypeTag<AudioSource>)
{
    return reflect::type<AudioSource>(
        "AudioSource", {.display_name = "Audio Source", .category = component_categories::AUDIO},
        reflect::field<&AudioSource::enabled>("enabled"), reflect::field<&AudioSource::sound>("sound"),
        reflect::field<&AudioSource::play_on_start>("play_on_start",
                                                    {.tooltip = "Plays when the entity appears in the running game"}),
        reflect::field<&AudioSource::volume>("volume", {.display_range = {0.0f, 2.0f}, .display_format = "%.2f"}),
        reflect::field<&AudioSource::pitch>("pitch", {.display_range = {0.1f, 4.0f}, .display_format = "%.2f"}));
}

}
