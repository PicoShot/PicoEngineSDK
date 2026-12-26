#pragma once

#include <pico/filesystem/file.hpp>

#include <cstddef>
#include <cstdint>
#include <vector>

namespace pico
{

inline constexpr std::uint32_t FRAMES_PER_PACKET = 960;
inline constexpr std::uint32_t MAX_PACKET_BYTES = 1'500;

struct CompressedAudio
{
    std::uint32_t skipped_frames = 0;
    std::vector<std::uint32_t> packet_ends;
    std::vector<std::byte> packets;
};

struct CompressedClip
{
    File file;
    std::uint64_t packets_offset = 0;
    std::uint32_t skipped_frames = 0;
    std::vector<std::uint32_t> packet_ends;

    [[nodiscard]] std::uint32_t byte_size() const noexcept { return packet_ends.empty() ? 0 : packet_ends.back(); }
};

}
