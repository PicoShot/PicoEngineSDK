#pragma once

#include <cstdint>
#include <span>
#include <vector>

namespace pico::detail
{

class MaterialEdits
{
public:
    static constexpr std::uint32_t REST_FRAMES = 30;

    struct Edit
    {
        std::uint32_t record = 0;
        std::uint64_t frame = 0;
    };

    void add(std::span<const std::uint32_t> records, std::uint64_t frame);
    void clear() noexcept { edits_.clear(); }

    [[nodiscard]] std::span<const Edit> take_settled(std::uint64_t frame);

private:
    std::vector<Edit> edits_;
    std::vector<Edit> settled_;
};

}
