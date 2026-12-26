#pragma once

#include <pico/assets/package/detail/package_format.hpp>
#include <pico/core/result.hpp>

#include <cstddef>
#include <cstdint>
#include <iosfwd>
#include <span>
#include <vector>

namespace pico
{
class JobSystem;
}

namespace pico::detail
{

enum class BlockStorage : std::uint8_t
{
    COMPRESSED,
    RAW
};

class BlockPacker
{
public:
    BlockPacker(std::ostream& output, JobSystem& jobs);

    [[nodiscard]] Result<std::span<std::byte>> add_block(std::size_t size, BlockStorage storage);
    [[nodiscard]] Result<std::vector<PackedBlock>> finish();

private:
    struct PendingBlock
    {
        std::size_t size = 0;
        BlockStorage storage = BlockStorage::COMPRESSED;
        std::span<const std::byte> stored;
        std::uint32_t checksum = 0;
    };

    void pack(std::size_t index);
    [[nodiscard]] Result<> write_pending();
    [[nodiscard]] std::span<std::byte> bytes_of(std::size_t index);

    std::ostream& output_;
    JobSystem& jobs_;
    std::vector<std::byte> bytes_;
    std::vector<std::byte> compressed_;
    std::vector<PendingBlock> pending_;
    std::vector<PackedBlock> written_;
};

}
