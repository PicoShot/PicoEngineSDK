#pragma once

#include <pico/core/api.hpp>
#include <pico/core/result.hpp>

#include <cstddef>
#include <cstdint>
#include <memory>
#include <span>
#include <vector>

namespace pico
{
namespace detail
{
class OpenFile;
}

class PICO_API File
{
public:
    [[nodiscard]] static File view(std::span<const std::byte> bytes);

    explicit File(std::unique_ptr<detail::OpenFile> file) noexcept;
    File(File&&) noexcept;
    File& operator=(File&&) noexcept;
    ~File();

    [[nodiscard]] std::uint64_t size() const noexcept;
    [[nodiscard]] std::uint64_t write_stamp() const noexcept;
    [[nodiscard]] Result<std::size_t> read_at(std::uint64_t offset, std::span<std::byte> buffer) const;
    [[nodiscard]] Result<> read_exactly(std::uint64_t offset, std::span<std::byte> buffer) const;
    [[nodiscard]] Result<std::vector<std::byte>> read_all() const;

private:
    std::unique_ptr<detail::OpenFile> file_;
};

}
