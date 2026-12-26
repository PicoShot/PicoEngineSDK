#pragma once

#include <pico/core/api.hpp>
#include <pico/core/result.hpp>
#include <pico/graphics/texture/builtin_texture.hpp>
#include <pico/graphics/texture/texture.hpp>
#include <pico/graphics/texture/texture_asset.hpp>
#include <pico/graphics/texture/texture_resize.hpp>
#include <pico/graphics/texture/texture_upload.hpp>

#include <cstdint>
#include <memory>
#include <optional>
#include <string_view>

namespace nvrhi
{
class IDevice;
}

namespace pico
{

class FileSystem;
class Renderer;
class TextureMemory;

namespace detail
{
class TextureTable;
class UploadCommands;
}

class PICO_API TextureLibrary
{
public:
    ~TextureLibrary();

    TextureLibrary(const TextureLibrary&) = delete;
    TextureLibrary& operator=(const TextureLibrary&) = delete;

    [[nodiscard]] Result<TextureRef> load(std::string_view path);
    [[nodiscard]] TextureRef find_loaded(std::string_view path) const;
    void remember(std::string_view path, const TextureRef& texture);
    [[nodiscard]] Result<TextureRef> create(std::string_view name, const TextureAsset& asset);
    [[nodiscard]] Result<TextureUpload> begin_upload(std::string_view name, std::shared_ptr<const TextureAsset> asset,
                                                     std::optional<TextureSource> source = {});
    [[nodiscard]] Result<TextureResize> begin_resize(const TextureRef& texture, std::uint32_t first_mip,
                                                     TextureAsset sharper_mips = {});
    [[nodiscard]] TextureMemory& memory() noexcept;
    [[nodiscard]] const TextureRef& builtin(BuiltinTexture texture) const noexcept;

private:
    friend class Renderer;
    struct Impl;

    [[nodiscard]] static Result<std::unique_ptr<TextureLibrary>> create(nvrhi::IDevice& device, const FileSystem& files,
                                                                        detail::TextureTable& table,
                                                                        detail::UploadCommands& uploads);
    explicit TextureLibrary(std::unique_ptr<Impl> impl) noexcept;

    std::unique_ptr<Impl> impl_;
};

}
