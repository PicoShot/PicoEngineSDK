#pragma once

#include <array>
#include <atomic>
#include <cstddef>
#include <optional>

namespace pico::detail
{

template <class T, std::size_t Capacity> class SpscQueue
{
    static_assert(Capacity > 0 && (Capacity & (Capacity - 1)) == 0, "The capacity must be a power of two");

public:
    [[nodiscard]] bool push(const T& value) noexcept
    {
        const auto written = written_.load(std::memory_order_relaxed);
        if (written - read_.load(std::memory_order_acquire) == Capacity)
        {
            return false;
        }
        items_[written % Capacity] = value;
        written_.store(written + 1, std::memory_order_release);
        return true;
    }

    [[nodiscard]] std::optional<T> pop() noexcept
    {
        const auto read = read_.load(std::memory_order_relaxed);
        if (read == written_.load(std::memory_order_acquire))
        {
            return std::nullopt;
        }
        const T value = items_[read % Capacity];
        read_.store(read + 1, std::memory_order_release);
        return value;
    }

private:
    static constexpr std::size_t CACHE_LINE = 64;

    std::array<T, Capacity> items_{};
    alignas(CACHE_LINE) std::atomic<std::size_t> written_{0};
    alignas(CACHE_LINE) std::atomic<std::size_t> read_{0};
};

}
