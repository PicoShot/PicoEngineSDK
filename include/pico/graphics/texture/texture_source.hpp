#pragma once

#include <pico/assets/asset_catalog.hpp>
#include <pico/assets/asset_key.hpp>
#include <pico/graphics/texture/texture_layout.hpp>

namespace pico
{

struct TextureSource
{
    AssetKey asset;
    AssetKind kind = AssetKind::TEXTURE;
    TextureLayout layout;
};

}
