#pragma once

#include <pico/assets/package/detail/package_archive.hpp>
#include <pico/filesystem/detail/file_backend.hpp>

#include <cstddef>
#include <functional>
#include <map>
#include <memory>
#include <set>
#include <string>
#include <string_view>
#include <vector>

namespace pico::detail
{

class PackageBackend final : public FileBackend
{
public:
    explicit PackageBackend(std::shared_ptr<const PackageArchive> archive);

    [[nodiscard]] Result<std::unique_ptr<OpenFile>> open(std::string_view path) const override;
    [[nodiscard]] bool exists(std::string_view path) const override;
    [[nodiscard]] Result<> list(std::string_view path, std::vector<DirectoryEntry>& out) const override;

private:
    void add_file(std::string path, std::size_t entry);

    std::shared_ptr<const PackageArchive> archive_;
    std::map<std::string, std::size_t, std::less<>> entries_;
    std::set<std::string, std::less<>> directories_;
};

}
