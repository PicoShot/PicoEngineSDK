#pragma once

#include <cstddef>
#include <cstdint>
#include <cstring>
#include <span>
#include <string>
#include <type_traits>
#include <vector>

namespace pico
{

class BinaryReader
{
public:
    explicit BinaryReader(std::span<const std::byte> data) noexcept : data_(data) {}

    template <class T>
        requires std::is_trivially_copyable_v<T>
    [[nodiscard]] T read() noexcept
    {
        T value{};
        if (const auto bytes = take(sizeof(T)); !bytes.empty())
        {
            std::memcpy(&value, bytes.data(), sizeof(T));
        }
        return value;
    }

    [[nodiscard]] std::string read_string()
    {
        const auto bytes = take(read<std::uint32_t>());
        return {reinterpret_cast<const char*>(bytes.data()), bytes.size()};
    }

    [[nodiscard]] std::vector<std::byte> read_bytes()
    {
        const auto bytes = take(read<std::uint64_t>());
        return {bytes.begin(), bytes.end()};
    }

    [[nodiscard]] bool ok() const noexcept { return ok_; }
    [[nodiscard]] bool at_end() const noexcept { return offset_ == data_.size(); }

private:
    std::span<const std::byte> take(std::uint64_t size) noexcept
    {
        if (!ok_ || size > data_.size() - offset_)
        {
            ok_ = false;
            return {};
        }
        const auto bytes = data_.subspan(offset_, static_cast<std::size_t>(size));
        offset_ += static_cast<std::size_t>(size);
        return bytes;
    }

    std::span<const std::byte> data_;
    std::size_t offset_ = 0;
    bool ok_ = true;
};

}
