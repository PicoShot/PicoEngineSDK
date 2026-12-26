#pragma once

#include <pico/core/api.hpp>
#include <pico/core/result.hpp>
#include <pico/graphics/reflection_probes/reflection_picture.hpp>

#include <cstddef>
#include <cstdint>
#include <string_view>
#include <vector>

namespace pico
{

class File;

inline constexpr std::string_view REFLECTION_PICTURE_EXTENSION = ".pprobe";

struct ReflectionPictureInfo
{
    std::uint32_t size = 0;
    Vec3 captured_from{0.0f};
    std::uint64_t scene_fingerprint = 0;
};

[[nodiscard]] PICO_API std::vector<std::byte> serialize(const ReflectionPictureData& picture,
                                                        std::uint64_t scene_fingerprint);
[[nodiscard]] PICO_API Result<ReflectionPictureInfo> read_reflection_picture_info(const File& file);
[[nodiscard]] PICO_API Result<ReflectionPictureData> read_reflection_picture(const File& file);

}
