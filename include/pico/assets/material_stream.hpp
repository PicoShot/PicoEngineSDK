#pragma once

#include <pico/assets/asset_catalog.hpp>
#include <pico/assets/asset_id.hpp>
#include <pico/assets/texture_stream.hpp>
#include <pico/core/api.hpp>
#include <pico/core/result.hpp>
#include <pico/graphics/material/material.hpp>
#include <pico/jobs/job_handle.hpp>

#include <chrono>
#include <map>
#include <memory>
#include <vector>

namespace pico
{

class FileSystem;
class JobSystem;
class MaterialAssets;

class MaterialSlot
{
public:
    [[nodiscard]] bool finished() const noexcept { return finished_; }
    [[nodiscard]] const MaterialRef& material() const noexcept { return material_; }

private:
    friend class MaterialStream;
    bool finished_ = false;
    MaterialRef material_;
};

using MaterialHandle = std::shared_ptr<const MaterialSlot>;

class PICO_API MaterialStream
{
public:
    static constexpr std::chrono::microseconds BUILD_TIME_PER_FRAME{1000};

    MaterialStream(const FileSystem& files, AssetManager& assets, JobSystem& jobs, TextureLibrary& textures,
                   MaterialAssets& materials) noexcept;
    ~MaterialStream();

    MaterialStream(const MaterialStream&) = delete;
    MaterialStream& operator=(const MaterialStream&) = delete;

    [[nodiscard]] MaterialHandle acquire(AssetId id);
    [[nodiscard]] TextureHandle acquire_texture(AssetId id);
    void update();

private:
    using TextureEntries = std::vector<AssetEntry>;

    struct StreamedMaterial
    {
        std::weak_ptr<MaterialSlot> slot;
        JobFuture<TextureEntries> reading;
        std::vector<TextureHandle> textures;
    };

    void request_textures();
    void build_materials();
    void build(AssetId id, MaterialSlot& slot);

    const FileSystem& files_;
    AssetManager& assets_;
    JobSystem& jobs_;
    MaterialAssets& materials_;
    TextureStream textures_;
    std::map<AssetId, StreamedMaterial> streamed_;
};

}
