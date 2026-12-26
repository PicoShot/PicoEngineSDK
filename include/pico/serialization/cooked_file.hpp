#pragma once

#include <pico/core/result.hpp>

#include <cstddef>
#include <cstdint>
#include <span>
#include <string_view>
#include <vector>

namespace pico
{
class File;
}

namespace pico::detail
{

struct CookedFormat
{
    std::uint32_t magic = 0;
    std::uint32_t version = 0;
    std::string_view name;
};

struct CookedDescription
{
    std::vector<std::byte> bytes;
    std::uint64_t payload_offset = 0;
    std::uint64_t payload_size = 0;
};

[[nodiscard]] std::vector<std::byte> write_cooked_file(const CookedFormat& format,
                                                       std::span<const std::byte> description,
                                                       std::span<const std::byte> payload);
[[nodiscard]] Result<CookedDescription> read_cooked_description(const File& file, const CookedFormat& format);

}
