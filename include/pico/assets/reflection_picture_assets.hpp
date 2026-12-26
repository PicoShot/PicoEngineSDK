#pragma once

#include <pico/core/api.hpp>
#include <pico/core/result.hpp>
#include <pico/graphics/quality/graphics_options.hpp>
#include <pico/graphics/reflection_probes/reflection_picture_source.hpp>
#include <pico/jobs/job_handle.hpp>

#include <cstdint>
#include <filesystem>
#include <map>
#include <memory>
#include <optional>

namespace pico
{

class AssetManager;
class ReflectionProbes;

class PICO_API ReflectionPictureAssets final : public ReflectionPictureSource
{
public:
    ReflectionPictureAssets(AssetManager& assets, ReflectionProbes& probes);
    ~ReflectionPictureAssets() override;

    ReflectionPictureAssets(const ReflectionPictureAssets&) = delete;
    ReflectionPictureAssets& operator=(const ReflectionPictureAssets&) = delete;

    [[nodiscard]] ReflectionPictureRef find(AssetId picture, PictureLoading loading) override;

private:
    struct Entry
    {
        JobFuture<Result<ReflectionPictureData>> loading;
        ReflectionPictureRef loaded;
        std::weak_ptr<const ReflectionPicture> shown;
        std::optional<std::filesystem::file_time_type> written;
        ReflectionProbeSize largest = ReflectionProbeSize::SIZE_512;
        std::uint64_t catalog_revision = 0;
        bool has_failed = false;
    };

    void follow_file(AssetId picture, Entry& entry) const;
    void start_loading(AssetId picture, Entry& entry);
    void finish_loading(AssetId picture, Entry& entry);

    AssetManager& assets_;
    ReflectionProbes& probes_;
    std::map<AssetId, Entry> entries_;
};

}
