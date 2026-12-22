#pragma once

#include <pico/profiling/frame_record.hpp>

#include <cstddef>
#include <vector>

namespace pico::profiler::detail
{

class FrameHistory
{
public:
    explicit FrameHistory(std::size_t capacity);

    void reset(std::size_t capacity);
    [[nodiscard]] FrameRecord& push();
    [[nodiscard]] FrameRecord* find(std::uint64_t frame_index) noexcept;

    [[nodiscard]] std::size_t size() const noexcept { return size_; }
    [[nodiscard]] std::size_t capacity() const noexcept { return frames_.size(); }
    [[nodiscard]] const FrameRecord& at(std::size_t index) const noexcept;

private:
    std::vector<FrameRecord> frames_;
    std::size_t next_ = 0;
    std::size_t size_ = 0;
};

}
