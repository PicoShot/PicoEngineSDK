#pragma once

#include <pico/core/api.hpp>
#include <pico/core/hash.hpp>
#include <pico/core/result.hpp>
#include <pico/filesystem/mount_layer.hpp>
#include <pico/filesystem/directory_entry.hpp>
#include <pico/filesystem/file.hpp>

#include <cstddef>
#include <filesystem>
#include <memory>
#include <mutex>
#include <optional>
#include <shared_mutex>
#include <span>
#include <string>
#include <string_view>
#include <unordered_map>
#include <vector>

namespace pico
{
namespace detail
{
class FileBackend;
struct MountAccess;
}

class AssetCatalog;
class PICO_API FileSystem
{
public:
    FileSystem();
    ~FileSystem();

    FileSystem(const FileSystem&) = delete;
    FileSystem& operator=(const FileSystem&) = delete;

    void index_assets(const AssetCatalog& catalog) const;
    [[nodiscard]] Result<File> open(std::string_view path) const;
    [[nodiscard]] Result<std::string> engine_path(StringId id) const;
    [[nodiscard]] Result<std::vector<std::byte>> read_all(StringId id) const;
    [[nodiscard]] Result<std::vector<std::byte>> read_all(std::string_view path) const;
    [[nodiscard]] Result<std::string> read_text(std::string_view path) const;
    [[nodiscard]] bool exists(std::string_view path) const;
    [[nodiscard]] Result<std::vector<DirectoryEntry>> list(std::string_view path) const;
    [[nodiscard]] Result<std::vector<DirectoryEntry>> list_sources(std::string_view path) const;

    [[nodiscard]] Result<> write(std::string_view path, std::span<const std::byte> data);
    [[nodiscard]] Result<> write_text(std::string_view path, std::string_view text);

    [[nodiscard]] std::optional<std::filesystem::path> native_path(std::string_view path) const;
    [[nodiscard]] std::optional<std::filesystem::path> source_native_path(std::string_view path) const;

    void mount_project(const std::filesystem::path& assets_directory, const std::filesystem::path& cache_directory,
                       const std::filesystem::path& meta_directory);
    void unmount_project();

private:
    friend struct detail::MountAccess;

    struct Mount
    {
        std::string prefix;
        std::shared_ptr<detail::FileBackend> backend;
        std::string root;
        int priority;
        bool writable;
        MountLayer layer;
    };

    [[nodiscard]] Result<std::vector<DirectoryEntry>> list_merged(std::string_view path, bool sources_only) const;

    [[nodiscard]] std::optional<std::filesystem::path> find_native_path(std::string_view path, bool sources_only) const;

    [[nodiscard]] std::span<const Mount> mounts_for(std::string_view prefix) const;

    mutable std::shared_mutex mutex_;
    std::vector<Mount> mounts_;
    mutable std::mutex index_mutex_;
    mutable std::unordered_map<StringId, std::string> engine_paths_;
};

}
