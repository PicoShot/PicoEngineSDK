#pragma once

#include <pico/assets/package/detail/package_archive.hpp>
#include <pico/filesystem/detail/file_backend.hpp>

#include <cstddef>
#include <cstdint>
#include <memory>
#include <mutex>
#include <optional>
#include <span>
#include <vector>

namespace pico::detail
{

class PackedFile final : public OpenFile
{
public:
    PackedFile(std::shared_ptr<const PackageArchive> archive, PackedAsset asset) noexcept;

    [[nodiscard]] std::uint64_t size() const noexcept override { return asset_.size; }
    [[nodiscard]] Result<std::size_t> read_at(std::uint64_t offset, std::span<std::byte> buffer) const override;

private:
    [[nodiscard]] std::size_t whole_blocks_within(std::uint64_t offset, std::size_t size) const noexcept;
    [[nodiscard]] Result<std::size_t> read_whole_blocks(std::size_t first, std::size_t count,
                                                        std::span<std::byte> buffer) const;
    [[nodiscard]] Result<std::size_t> read_inside_block(std::size_t block, std::size_t offset,
                                                        std::span<std::byte> buffer) const;
    [[nodiscard]] Result<> decode_blocks(std::size_t first, std::size_t count, std::span<std::byte> bytes) const;

    std::shared_ptr<const PackageArchive> archive_;
    PackedAsset asset_;
    mutable std::mutex mutex_;
    mutable std::vector<std::byte> stored_;
    mutable std::vector<std::byte> last_bytes_;
    mutable std::optional<std::size_t> last_block_;
};

}
