#pragma once

#include <pico/core/api.hpp>
#include <pico/core/hash.hpp>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>
#include <unordered_set>
#include <vector>

namespace pico::gui
{
enum class SelectMode
{
    Replace,
    Toggle,
    Extend
};

class PICO_API CollectionSelection
{
public:
    void assign(std::span<const StringId> ids);
    void select(std::size_t index, SelectMode mode = SelectMode::Replace);
    void select_all();
    void clear();

    [[nodiscard]] bool selected(std::size_t index) const;
    [[nodiscard]] std::size_t size() const noexcept { return selected_.size(); }
    [[nodiscard]] std::size_t item_count() const noexcept { return ids_.size(); }
    [[nodiscard]] std::optional<std::size_t> cursor() const noexcept { return cursor_; }
    [[nodiscard]] std::optional<std::size_t> find(StringId id) const;
    [[nodiscard]] StringId id(std::size_t index) const { return ids_[index]; }
    [[nodiscard]] std::vector<std::size_t> indices() const;

private:
    std::vector<StringId> ids_;
    std::unordered_set<StringId> selected_;
    std::optional<std::size_t> cursor_;
    std::optional<std::size_t> anchor_;
};

enum class CollectionStep
{
    Left,
    Right,
    Up,
    Down,
    PageUp,
    PageDown,
    First,
    Last
};

struct CollectionShape
{
    std::size_t count = 0;
    std::size_t columns = 1;
    std::size_t rows_per_page = 1;
};

[[nodiscard]] PICO_API std::size_t step_collection_cursor(CollectionShape shape, std::optional<std::size_t> cursor,
                                                          CollectionStep step);
}
