#pragma once

#include <pico/core/result.hpp>
#include <pico/graphics/texture/texture_layout.hpp>

#include <cstddef>
#include <span>
#include <vector>

namespace pico
{
class BinaryReader;
class BinaryWriter;
struct TextureAsset;
}

namespace pico::detail
{

struct CookedDescription;

struct TexturePayload
{
    std::vector<TextureLayout> layouts;
    std::vector<std::byte> bytes;
};

[[nodiscard]] TexturePayload pack_texture_payload(std::span<const TextureAsset* const> textures);
void write_texture_layout(BinaryWriter& writer, const TextureLayout& layout);
[[nodiscard]] Result<TextureLayout> read_texture_layout(BinaryReader& reader, const CookedDescription& description);

}
