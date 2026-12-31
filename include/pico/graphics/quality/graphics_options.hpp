#pragma once

#include <pico/reflection/describe.hpp>

#include <cstdint>

namespace pico
{

enum class TextureSize : std::uint32_t
{
    UNLIMITED = 0,
    SIZE_512 = 512,
    SIZE_1024 = 1024,
    SIZE_2048 = 2048,
    SIZE_4096 = 4096,
    SIZE_8192 = 8192,
};

enum class TextureFiltering : std::uint32_t
{
    OFF = 1,
    X2 = 2,
    X4 = 4,
    X8 = 8,
    X16 = 16,
};

enum class ShadowResolution : std::uint32_t
{
    SIZE_512 = 512,
    SIZE_1024 = 1024,
    SIZE_2048 = 2048,
    SIZE_4096 = 4096,
};

enum class ShadowCascades : std::uint32_t
{
    ONE = 1,
    TWO = 2,
    THREE = 3,
    FOUR = 4,
};

enum class LocalShadowResolution : std::uint32_t
{
    SIZE_256 = 256,
    SIZE_512 = 512,
    SIZE_1024 = 1024,
    SIZE_2048 = 2048,
};

enum class ShadowFiltering : std::uint32_t
{
    STANDARD = 0,
    SOFT = 1,
};

enum class AmbientOcclusionQuality : std::uint32_t
{
    OFF = 0,
    LOW = 1,
    MEDIUM = 2,
    HIGH = 3,
};

enum class IndirectLightQuality : std::uint32_t
{
    OFF = 0,
    LOW = 1,
    MEDIUM = 2,
    HIGH = 3,
};

enum class ReflectionQuality : std::uint32_t
{
    OFF = 0,
    LOW = 1,
    MEDIUM = 2,
    HIGH = 3,
};

enum class CloudQuality : std::uint32_t
{
    LOW = 1,
    MEDIUM = 2,
    HIGH = 3,
};

enum class ReflectionProbeSize : std::uint32_t
{
    SIZE_128 = 128,
    SIZE_256 = 256,
    SIZE_512 = 512,
};

enum class TerrainQuality : std::uint32_t
{
    LOW = 1,
    MEDIUM = 2,
    HIGH = 3,
    ULTRA = 4,
};

enum class VegetationDistance : std::uint32_t
{
    LOW = 1,
    MEDIUM = 2,
    HIGH = 3,
    ULTRA = 4,
};

enum class GrassQuality : std::uint32_t
{
    OFF = 0,
    LOW = 1,
    MEDIUM = 2,
    HIGH = 3,
};

constexpr auto describe(reflect::TypeTag<TerrainQuality>)
{
    return reflect::enumeration<TerrainQuality>("TerrainQuality", {{TerrainQuality::LOW, "Low"},
                                                                   {TerrainQuality::MEDIUM, "Medium"},
                                                                   {TerrainQuality::HIGH, "High"},
                                                                   {TerrainQuality::ULTRA, "Ultra"}});
}

constexpr auto describe(reflect::TypeTag<VegetationDistance>)
{
    return reflect::enumeration<VegetationDistance>("VegetationDistance", {{VegetationDistance::LOW, "Low"},
                                                                           {VegetationDistance::MEDIUM, "Medium"},
                                                                           {VegetationDistance::HIGH, "High"},
                                                                           {VegetationDistance::ULTRA, "Ultra"}});
}

constexpr auto describe(reflect::TypeTag<GrassQuality>)
{
    return reflect::enumeration<GrassQuality>("GrassQuality", {{GrassQuality::OFF, "Off"},
                                                               {GrassQuality::LOW, "Low"},
                                                               {GrassQuality::MEDIUM, "Medium"},
                                                               {GrassQuality::HIGH, "High"}});
}

constexpr auto describe(reflect::TypeTag<CloudQuality>)
{
    return reflect::enumeration<CloudQuality>(
        "CloudQuality", {{CloudQuality::LOW, "Low"}, {CloudQuality::MEDIUM, "Medium"}, {CloudQuality::HIGH, "High"}});
}

constexpr auto describe(reflect::TypeTag<ReflectionProbeSize>)
{
    return reflect::enumeration<ReflectionProbeSize>("ReflectionProbeSize", {{ReflectionProbeSize::SIZE_128, "128"},
                                                                             {ReflectionProbeSize::SIZE_256, "256"},
                                                                             {ReflectionProbeSize::SIZE_512, "512"}});
}

constexpr auto describe(reflect::TypeTag<ReflectionQuality>)
{
    return reflect::enumeration<ReflectionQuality>("ReflectionQuality", {{ReflectionQuality::OFF, "Off"},
                                                                         {ReflectionQuality::LOW, "Low"},
                                                                         {ReflectionQuality::MEDIUM, "Medium"},
                                                                         {ReflectionQuality::HIGH, "High"}});
}

constexpr auto describe(reflect::TypeTag<IndirectLightQuality>)
{
    return reflect::enumeration<IndirectLightQuality>("IndirectLightQuality", {{IndirectLightQuality::OFF, "Off"},
                                                                               {IndirectLightQuality::LOW, "Low"},
                                                                               {IndirectLightQuality::MEDIUM, "Medium"},
                                                                               {IndirectLightQuality::HIGH, "High"}});
}

constexpr auto describe(reflect::TypeTag<AmbientOcclusionQuality>)
{
    return reflect::enumeration<AmbientOcclusionQuality>("AmbientOcclusionQuality",
                                                         {{AmbientOcclusionQuality::OFF, "Off"},
                                                          {AmbientOcclusionQuality::LOW, "Low"},
                                                          {AmbientOcclusionQuality::MEDIUM, "Medium"},
                                                          {AmbientOcclusionQuality::HIGH, "High"}});
}

constexpr auto describe(reflect::TypeTag<TextureSize>)
{
    return reflect::enumeration<TextureSize>("TextureSize", {{TextureSize::SIZE_512, "512"},
                                                             {TextureSize::SIZE_1024, "1024"},
                                                             {TextureSize::SIZE_2048, "2048"},
                                                             {TextureSize::SIZE_4096, "4096"},
                                                             {TextureSize::SIZE_8192, "8192"},
                                                             {TextureSize::UNLIMITED, "Unlimited"}});
}

constexpr auto describe(reflect::TypeTag<TextureFiltering>)
{
    return reflect::enumeration<TextureFiltering>("TextureFiltering", {{TextureFiltering::OFF, "Off"},
                                                                       {TextureFiltering::X2, "2x"},
                                                                       {TextureFiltering::X4, "4x"},
                                                                       {TextureFiltering::X8, "8x"},
                                                                       {TextureFiltering::X16, "16x"}});
}

constexpr auto describe(reflect::TypeTag<ShadowResolution>)
{
    return reflect::enumeration<ShadowResolution>("ShadowResolution", {{ShadowResolution::SIZE_512, "512"},
                                                                       {ShadowResolution::SIZE_1024, "1024"},
                                                                       {ShadowResolution::SIZE_2048, "2048"},
                                                                       {ShadowResolution::SIZE_4096, "4096"}});
}

constexpr auto describe(reflect::TypeTag<ShadowCascades>)
{
    return reflect::enumeration<ShadowCascades>("ShadowCascades", {{ShadowCascades::ONE, "1"},
                                                                   {ShadowCascades::TWO, "2"},
                                                                   {ShadowCascades::THREE, "3"},
                                                                   {ShadowCascades::FOUR, "4"}});
}

constexpr auto describe(reflect::TypeTag<ShadowFiltering>)
{
    return reflect::enumeration<ShadowFiltering>(
        "ShadowFiltering", {{ShadowFiltering::STANDARD, "Standard"}, {ShadowFiltering::SOFT, "Soft"}});
}

constexpr auto describe(reflect::TypeTag<LocalShadowResolution>)
{
    return reflect::enumeration<LocalShadowResolution>("LocalShadowResolution",
                                                       {{LocalShadowResolution::SIZE_256, "256"},
                                                        {LocalShadowResolution::SIZE_512, "512"},
                                                        {LocalShadowResolution::SIZE_1024, "1024"},
                                                        {LocalShadowResolution::SIZE_2048, "2048"}});
}

}
