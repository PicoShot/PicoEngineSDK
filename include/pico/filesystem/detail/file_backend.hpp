#pragma once

#include <pico/core/result.hpp>
#include <pico/filesystem/directory_entry.hpp>

#include <cstddef>
#include <cstdint>
#include <filesystem>
#include <memory>
#include <optional>
#include <span>
#include <string_view>
#include <vector>

namespace pico::detail
{

class OpenFile
{
public:
    virtual ~OpenFile() = default;

    [[nodiscard]] virtual std::uint64_t size() const noexcept = 0;
    [[nodiscard]] virtual std::uint64_t write_stamp() const noexcept { return 0; }
    [[nodiscard]] virtual Result<std::size_t> read_at(std::uint64_t offset, std::span<std::byte> buffer) const = 0;
};

class FileBackend
{
public:
    virtual ~FileBackend() = default;

    [[nodiscard]] virtual Result<std::unique_ptr<OpenFile>> open(std::string_view path) const = 0;
    [[nodiscard]] virtual bool exists(std::string_view path) const = 0;
    [[nodiscard]] virtual Result<> list(std::string_view path, std::vector<DirectoryEntry>& out) const = 0;

    [[nodiscard]] virtual Result<> write(std::string_view path, std::span<const std::byte> data)
    {
        (void)path;
        (void)data;
        return make_error(ErrorCode::ACCESS_DENIED, "Backend is read-only");
    }

    [[nodiscard]] virtual std::optional<std::filesystem::path> native_path(std::string_view path) const
    {
        (void)path;
        return std::nullopt;
    }
};

}
