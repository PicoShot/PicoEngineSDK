#pragma once

#include <pico/assets/asset_ref.hpp>
#include <pico/graphics/settings/render_settings_categories.hpp>
#include <pico/graphics/sky/sky_image_hints.hpp>
#include <pico/math/types.hpp>
#include <pico/reflection/describe.hpp>

namespace pico
{

struct PanoramaSkySettings
{
    AssetRef<TextureAsset> texture;
    float rotation_degrees = 0.0f;
    float exposure = 0.0f;
    Vec3 tint{1.0f};
    bool operator==(const PanoramaSkySettings&) const = default;
};

constexpr auto describe(reflect::TypeTag<PanoramaSkySettings>)
{
    using Settings = PanoramaSkySettings;
    return reflect::type<Settings>(
        "PanoramaSkySettings", {.display_name = "HDRI Panorama", .category = render_settings_categories::ENVIRONMENT},
        reflect::field<&Settings::texture>(
            "texture", {.tooltip = "A 360 degree image twice as wide as it is tall. Use a .hdr file, so bright parts "
                                   "like the sun can light the scene"}),
        reflect::field<&Settings::rotation_degrees>("rotation_degrees", sky_image_hints::ROTATION),
        reflect::field<&Settings::exposure>("exposure", sky_image_hints::EXPOSURE),
        reflect::field<&Settings::tint>("tint", sky_image_hints::TINT));
}

}
