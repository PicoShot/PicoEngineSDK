#pragma once

#include <algorithm>
#include <cstddef>
#include <memory>
#include <new>
#include <string_view>
#include <type_traits>
#include <utility>
#include <vector>

namespace pico
{

class LinearArena
{
public:
    explicit LinearArena(std::size_t block_size = 16 * 1024) : block_size_(block_size) {}

    template <class T, class... Args> [[nodiscard]] T* create(Args&&... args)
    {
        static_assert(std::is_trivially_destructible_v<T>, "LinearArena never runs destructors");
        return new (allocate(sizeof(T), alignof(T))) T(std::forward<Args>(args)...);
    }

    [[nodiscard]] const char* copy_string(std::string_view text)
    {
        auto* copy = static_cast<char*>(allocate(text.size() + 1, alignof(char)));
        *std::ranges::copy(text, copy).out = '\0';
        return copy;
    }

    void reset() noexcept
    {
        block_ = 0;
        offset_ = 0;
    }

private:
    void* allocate(std::size_t size, std::size_t alignment)
    {
        while (true)
        {
            if (block_ == blocks_.size())
            {
                blocks_.push_back(std::make_unique<std::byte[]>(std::max(block_size_, size + alignment)));
                sizes_.push_back(std::max(block_size_, size + alignment));
            }
            const auto aligned = (offset_ + alignment - 1) & ~(alignment - 1);
            if (aligned + size <= sizes_[block_])
            {
                offset_ = aligned + size;
                return blocks_[block_].get() + aligned;
            }
            ++block_;
            offset_ = 0;
        }
    }

    std::size_t block_size_;
    std::vector<std::unique_ptr<std::byte[]>> blocks_;
    std::vector<std::size_t> sizes_;
    std::size_t block_ = 0;
    std::size_t offset_ = 0;
};

}
