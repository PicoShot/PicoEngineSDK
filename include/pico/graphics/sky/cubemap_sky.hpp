#pragma once

#include <pico/assets/asset_ref.hpp>
#include <pico/graphics/settings/render_settings_categories.hpp>
#include <pico/graphics/sky/sky_image_hints.hpp>
#include <pico/math/types.hpp>
#include <pico/reflection/describe.hpp>

#include <cstdint>

namespace pico
{

enum class CubemapSource : std::uint8_t
{
    ONE_IMAGE = 0,
    SIX_IMAGES = 1,
};

struct CubemapSkySettings
{
    CubemapSource source = CubemapSource::ONE_IMAGE;
    AssetRef<TextureAsset> texture;
    AssetRef<TextureAsset> front;
    AssetRef<TextureAsset> back;
    AssetRef<TextureAsset> left;
    AssetRef<TextureAsset> right;
    AssetRef<TextureAsset> up;
    AssetRef<TextureAsset> down;
    float rotation_degrees = 0.0f;
    float exposure = 0.0f;
    Vec3 tint{1.0f};

    [[nodiscard]] bool has_all_images() const noexcept
    {
        return source == CubemapSource::ONE_IMAGE ? static_cast<bool>(texture)
                                                  : front && back && left && right && up && down;
    }

    bool operator==(const CubemapSkySettings&) const = default;
};

constexpr auto describe(reflect::TypeTag<CubemapSource>)
{
    return reflect::enumeration<CubemapSource>(
        "CubemapSource", {{CubemapSource::ONE_IMAGE, "One Image"}, {CubemapSource::SIX_IMAGES, "Six Images"}});
}

constexpr auto describe(reflect::TypeTag<CubemapSkySettings>)
{
    using Settings = CubemapSkySettings;
    constexpr auto SHOWN_FOR_SIX = reflect::when("source", CubemapSource::SIX_IMAGES);
    return reflect::type<Settings>(
        "CubemapSkySettings", {.display_name = "Cubemap", .category = render_settings_categories::ENVIRONMENT},
        reflect::field<&Settings::source>("source"),
        reflect::field<&Settings::texture>(
            "texture", {.shown_when = reflect::when("source", CubemapSource::ONE_IMAGE),
                        .tooltip = "All six sides in one image: a cross (4:3 or 3:4) or a strip (6:1 or 1:6). Strips "
                                   "go right, left, up, down, front, back"}),
        reflect::field<&Settings::front>("front", {.display_name = "Front (+Z)", .shown_when = SHOWN_FOR_SIX}),
        reflect::field<&Settings::back>("back", {.display_name = "Back (-Z)", .shown_when = SHOWN_FOR_SIX}),
        reflect::field<&Settings::left>("left", {.display_name = "Left (-X)", .shown_when = SHOWN_FOR_SIX}),
        reflect::field<&Settings::right>("right", {.display_name = "Right (+X)", .shown_when = SHOWN_FOR_SIX}),
        reflect::field<&Settings::up>("up", {.display_name = "Up (+Y)", .shown_when = SHOWN_FOR_SIX}),
        reflect::field<&Settings::down>("down", {.display_name = "Down (-Y)", .shown_when = SHOWN_FOR_SIX}),
        reflect::field<&Settings::rotation_degrees>("rotation_degrees", sky_image_hints::ROTATION),
        reflect::field<&Settings::exposure>("exposure", sky_image_hints::EXPOSURE),
        reflect::field<&Settings::tint>("tint", sky_image_hints::TINT));
}

}
