#pragma once

#include <pico/core/api.hpp>

#include <cstdint>
#include <optional>
#include <vector>

namespace pico::detail
{

class PICO_API RangeAllocator
{
public:
    explicit RangeAllocator(std::uint64_t capacity) : capacity_(capacity) { free_.push_back({0, capacity}); }

    [[nodiscard]] std::optional<std::uint64_t> allocate(std::uint64_t size);
    [[nodiscard]] bool can_allocate(std::uint64_t size) const noexcept;
    void free(std::uint64_t offset, std::uint64_t size);
    void grow(std::uint64_t capacity);
    void shrink(std::uint64_t capacity);

    [[nodiscard]] std::uint64_t capacity() const noexcept { return capacity_; }
    [[nodiscard]] std::uint64_t used_end() const noexcept;

private:
    struct Range
    {
        std::uint64_t offset = 0;
        std::uint64_t size = 0;
    };

    void insert_free(Range range);

    std::uint64_t capacity_;
    std::vector<Range> free_;
};

}
