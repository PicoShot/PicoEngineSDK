#pragma once

#include <algorithm>
#include <array>
#include <string_view>

namespace pico
{

inline constexpr std::array<std::string_view, 5> TEXTURE_SOURCE_EXTENSIONS = {".png", ".jpg", ".jpeg", ".tga", ".hdr"};
inline constexpr std::array<std::string_view, 4> MODEL_SOURCE_EXTENSIONS = {".gltf", ".glb", ".obj", ".fbx"};
inline constexpr std::array<std::string_view, 5> AUDIO_SOURCE_EXTENSIONS = {".wav", ".flac", ".mp3", ".ogg", ".opus"};
inline constexpr std::array<std::string_view, 1> SHADER_SOURCE_EXTENSIONS = {".slang"};
inline constexpr std::array<std::string_view, 1> SHADER_GRAPH_EXTENSIONS = {".pgraph"};
inline constexpr std::string_view SHADER_SUBGRAPH_EXTENSION = ".psubgraph";

[[nodiscard]] constexpr bool is_same_extension(std::string_view left, std::string_view right) noexcept
{
    constexpr auto lower = [](char character)
    { return character >= 'A' && character <= 'Z' ? static_cast<char>(character - 'A' + 'a') : character; };
    return std::ranges::equal(left, right, {}, lower, lower);
}

[[nodiscard]] constexpr std::string_view cooked_extension_of(std::string_view source_extension) noexcept
{
    const auto is_source = [&](std::string_view extension) { return is_same_extension(extension, source_extension); };
    if (std::ranges::any_of(TEXTURE_SOURCE_EXTENSIONS, is_source))
    {
        return ".ptex";
    }
    if (std::ranges::any_of(MODEL_SOURCE_EXTENSIONS, is_source))
    {
        return ".pmodel";
    }
    if (std::ranges::any_of(AUDIO_SOURCE_EXTENSIONS, is_source))
    {
        return ".paudio";
    }
    if (std::ranges::any_of(SHADER_SOURCE_EXTENSIONS, is_source) ||
        std::ranges::any_of(SHADER_GRAPH_EXTENSIONS, is_source))
    {
        return ".pshader";
    }
    return source_extension;
}

}
