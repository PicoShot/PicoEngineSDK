#pragma once

#include <pico/assets/asset_manager.hpp>
#include <pico/core/hash.hpp>
#include <pico/game/detail/declaration.hpp>
#include <pico/game/detail/game_asset_path.hpp>

#include <string_view>

namespace pico
{

struct DeclaredAsset
{
    std::string_view written_path;
    std::string_view path;
    std::string_view file;
    int line = 0;
};

struct GameAsset
{
    std::string_view path;
    StringId id;

    operator AssetKey() const noexcept { return id; }
    operator AssetReference() const { return AssetReference::to_path(path); }
};

namespace detail
{

template <TextLiteral Written, TextLiteral File, int Line> struct AssetUse
{
    static_assert(is_valid_asset_path(Written.view()),
                  "PICO_ASSET needs a path inside the assets folder, such as \"models/tree.glb\"");

    static constexpr auto PATH = catalog_path<Written>();
    static inline const Declaration<DeclaredAsset> declaration{
        {.written_path = Written.view(), .path = PATH.view(), .file = File.view(), .line = Line}};
};

template <TextLiteral Written, TextLiteral File, int Line> [[nodiscard]] GameAsset use_asset() noexcept
{
    using Use = AssetUse<Written, File, Line>;
    static_cast<void>(&Use::declaration);
    return {.path = Use::PATH.view(), .id = hash_id(Use::PATH.view())};
}

}

}

#define PICO_ASSET(path) (::pico::detail::use_asset<path, __FILE_NAME__, __LINE__>())
