#pragma once

#include <pico/core/api.hpp>
#include <pico/filesystem/detail/file_backend.hpp>

#include <filesystem>

namespace pico::detail
{

class PICO_API FolderBackend final : public FileBackend
{
public:
    explicit FolderBackend(std::filesystem::path root);

    [[nodiscard]] Result<std::unique_ptr<OpenFile>> open(std::string_view path) const override;
    [[nodiscard]] bool exists(std::string_view path) const override;
    [[nodiscard]] Result<> list(std::string_view path, std::vector<DirectoryEntry>& out) const override;
    [[nodiscard]] Result<> write(std::string_view path, std::span<const std::byte> data) override;
    [[nodiscard]] std::optional<std::filesystem::path> native_path(std::string_view path) const override;

private:
    [[nodiscard]] std::filesystem::path resolve(std::string_view path) const;
    [[nodiscard]] bool exists_with_exact_case(std::string_view path) const;

    std::filesystem::path root_;
};

}
