#pragma once

#include <cstddef>
#include <cstdint>
#include <span>
#include <vector>

namespace pico::detail
{

[[nodiscard]] std::uint64_t stored_checksum(std::span<const std::byte> stored) noexcept;
[[nodiscard]] std::uint32_t block_checksum(std::span<const std::byte> stored) noexcept;

[[nodiscard]] std::size_t compress_block(std::span<const std::byte> bytes, std::span<std::byte> stored) noexcept;
[[nodiscard]] std::vector<std::byte> compress_fully(std::span<const std::byte> bytes);
[[nodiscard]] bool decompress_block(std::span<const std::byte> stored, std::span<std::byte> bytes) noexcept;

}
