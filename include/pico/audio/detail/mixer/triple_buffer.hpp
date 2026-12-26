#pragma once

#include <array>
#include <atomic>
#include <cstdint>

namespace pico::detail
{

template <class T> class TripleBuffer
{
public:
    void publish(const T& value) noexcept
    {
        buffers_[write_] = value;
        write_ = shared_.exchange(static_cast<std::uint8_t>(write_ | FRESH), std::memory_order_acq_rel) & INDEX;
    }

    [[nodiscard]] const T& latest() noexcept
    {
        if ((shared_.load(std::memory_order_relaxed) & FRESH) != 0)
        {
            read_ = shared_.exchange(read_, std::memory_order_acq_rel) & INDEX;
        }
        return buffers_[read_];
    }

private:
    static constexpr std::uint8_t INDEX = 0x3;
    static constexpr std::uint8_t FRESH = 0x4;

    std::array<T, 3> buffers_{};
    std::uint8_t write_ = 0;
    std::atomic<std::uint8_t> shared_{1};
    std::uint8_t read_ = 2;
};

}
