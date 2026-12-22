#pragma once

#include <algorithm>
#include <atomic>
#include <cstddef>

namespace pico::detail
{

class ParallelBatch
{
public:
    using Body = void (*)(void* context, std::size_t begin, std::size_t end);

    ParallelBatch(std::size_t count, std::size_t batch_size, Body body, void* context) noexcept
        : count_(count), batch_size_(std::clamp<std::size_t>(batch_size, 1, std::max<std::size_t>(count, 1))),
          body_(body), context_(context)
    {
    }

    ParallelBatch(const ParallelBatch&) = delete;
    ParallelBatch& operator=(const ParallelBatch&) = delete;

    [[nodiscard]] std::size_t piece_count() const noexcept
    {
        return count_ / batch_size_ + (count_ % batch_size_ == 0 ? 0 : 1);
    }

    [[nodiscard]] bool has_unclaimed_pieces() const noexcept { return next_.load(std::memory_order_relaxed) < count_; }

    void run_pieces()
    {
        for (auto begin = claim(); begin < count_; begin = claim())
        {
            body_(context_, begin, begin + std::min(batch_size_, count_ - begin));
        }
    }

    void join() noexcept { helpers_.fetch_add(1, std::memory_order_relaxed); }
    void leave() noexcept { helpers_.fetch_sub(1, std::memory_order_release); }
    [[nodiscard]] bool has_helpers() const noexcept { return helpers_.load(std::memory_order_acquire) != 0; }

private:
    [[nodiscard]] std::size_t claim() noexcept { return next_.fetch_add(batch_size_, std::memory_order_relaxed); }

    std::size_t count_;
    std::size_t batch_size_;
    Body body_;
    void* context_;
    std::atomic<std::size_t> next_{0};
    std::atomic<std::size_t> helpers_{0};
};

}
