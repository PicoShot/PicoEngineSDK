#pragma once

#include <cstddef>
#include <cstdint>
#include <cstring>
#include <span>
#include <string_view>
#include <type_traits>
#include <utility>
#include <vector>

namespace pico
{

class BinaryWriter
{
public:
    template <class T>
        requires std::is_trivially_copyable_v<T>
    void write(const T& value)
    {
        const auto offset = bytes_.size();
        bytes_.resize(offset + sizeof(T));
        std::memcpy(bytes_.data() + offset, &value, sizeof(T));
    }

    void write_string(std::string_view text)
    {
        write(static_cast<std::uint32_t>(text.size()));
        write_raw(std::as_bytes(std::span(text)));
    }

    void write_bytes(std::span<const std::byte> data)
    {
        write(static_cast<std::uint64_t>(data.size()));
        write_raw(data);
    }

    template <class T>
        requires std::is_trivially_copyable_v<T>
    void write_array(const std::vector<T>& values)
    {
        write_bytes(std::as_bytes(std::span(values)));
    }

    [[nodiscard]] std::span<const std::byte> bytes() const noexcept { return bytes_; }
    [[nodiscard]] std::vector<std::byte> take() noexcept { return std::move(bytes_); }

private:
    void write_raw(std::span<const std::byte> data) { bytes_.insert(bytes_.end(), data.begin(), data.end()); }

    std::vector<std::byte> bytes_;
};

}
