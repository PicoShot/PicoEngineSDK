#pragma once

#include <pico/assets/asset_id.hpp>
#include <pico/assets/asset_reference.hpp>

#include <cstdint>

namespace pico
{

struct AudioClip;
class Material;
class Model;
struct PhysicsMaterial;
struct Prefab;
class ReflectionPicture;
struct SceneDocument;
struct Sound;
struct TerrainDocument;
struct TextureAsset;

enum class AssetRefType : std::uint8_t
{
    MODEL,
    MATERIAL,
    TEXTURE,
    SCENE,
    PHYSICS_MATERIAL,
    REFLECTION_PICTURE,
    PREFAB,
    SOUND,
    AUDIO_CLIP,
    TERRAIN,
};

namespace detail
{
template <class T> struct AssetRefTypeOf;
template <> struct AssetRefTypeOf<Model>
{
    static constexpr auto VALUE = AssetRefType::MODEL;
};
template <> struct AssetRefTypeOf<Material>
{
    static constexpr auto VALUE = AssetRefType::MATERIAL;
};
template <> struct AssetRefTypeOf<TextureAsset>
{
    static constexpr auto VALUE = AssetRefType::TEXTURE;
};
template <> struct AssetRefTypeOf<SceneDocument>
{
    static constexpr auto VALUE = AssetRefType::SCENE;
};
template <> struct AssetRefTypeOf<PhysicsMaterial>
{
    static constexpr auto VALUE = AssetRefType::PHYSICS_MATERIAL;
};
template <> struct AssetRefTypeOf<ReflectionPicture>
{
    static constexpr auto VALUE = AssetRefType::REFLECTION_PICTURE;
};
template <> struct AssetRefTypeOf<Prefab>
{
    static constexpr auto VALUE = AssetRefType::PREFAB;
};
template <> struct AssetRefTypeOf<Sound>
{
    static constexpr auto VALUE = AssetRefType::SOUND;
};
template <> struct AssetRefTypeOf<AudioClip>
{
    static constexpr auto VALUE = AssetRefType::AUDIO_CLIP;
};
template <> struct AssetRefTypeOf<TerrainDocument>
{
    static constexpr auto VALUE = AssetRefType::TERRAIN;
};
}

template <class T> struct AssetRef
{
    static constexpr AssetRefType TYPE = detail::AssetRefTypeOf<T>::VALUE;

    AssetId id;

    [[nodiscard]] constexpr bool empty() const noexcept { return id == AssetId{}; }
    explicit constexpr operator bool() const noexcept { return !empty(); }
    constexpr operator AssetId() const noexcept { return id; }
    operator AssetReference() const { return AssetReference::to_asset(id); }

    bool operator==(const AssetRef&) const = default;
};

template <class T> inline constexpr bool IS_ASSET_REF = false;
template <class T> inline constexpr bool IS_ASSET_REF<AssetRef<T>> = true;

}
