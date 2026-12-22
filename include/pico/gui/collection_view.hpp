#pragma once

#include <pico/core/api.hpp>
#include <pico/gui/collection_selection.hpp>
#include <pico/gui/gui.hpp>
#include <optional>
#include <span>
#include <string>
#include <string_view>

namespace pico::gui
{
enum class CollectionLayout
{
    Grid,
    List
};

struct CollectionItem
{
    std::string_view label;
    const char* icon = nullptr;
    ImageRef texture{};
    bool renameable = false;
    RenameSelection rename_selection = RenameSelection::All;
};

struct CollectionColumn
{
    const char* label = "";
    float width = 0;
    bool align_right = false;
    bool sortable = true;
};

struct CollectionSort
{
    std::size_t column = 0;
    bool descending = false;
    bool operator==(const CollectionSort&) const = default;
};

class CollectionSource
{
public:
    virtual ~CollectionSource() = default;
    [[nodiscard]] virtual std::string_view label(std::size_t index) = 0;
    [[nodiscard]] virtual CollectionItem item(std::size_t index) = 0;
    [[nodiscard]] virtual std::string_view cell(std::size_t index, std::size_t column) = 0;
    virtual void after_item(std::size_t index, const Interaction& interaction) = 0;
    virtual void draw_empty() = 0;
    virtual void draw_background_menu() = 0;
};

struct CollectionOptions
{
    CollectionLayout layout = CollectionLayout::Grid;
    float tile_size = 96;
    float row_height = 24;
    std::span<const CollectionColumn> columns{};
    CollectionSort sort{};
};

struct CollectionRename
{
    std::size_t index = 0;
    std::string name;
};

struct CollectionEvents
{
    bool selection_changed = false;
    std::optional<std::size_t> opened;
    std::optional<CollectionRename> renamed;
    std::optional<CollectionSort> sorted;
    float zoom_steps = 0;
};

class PICO_API CollectionView
{
public:
    void assign(std::span<const StringId> ids);
    void begin_rename(std::size_t index, std::string_view name, RenameSelection selection);
    void select(std::size_t index, SelectMode mode = SelectMode::Replace);
    void clear_selection() { selection_.clear(); }
    void request_focus() { focus_requested_ = true; }
    void scroll_to_top() { scroll_to_top_requested_ = true; }

    [[nodiscard]] const CollectionSelection& selection() const noexcept { return selection_; }
    [[nodiscard]] bool renaming() const noexcept { return rename_id_.has_value(); }

    CollectionEvents draw(const char* key, const CollectionOptions& options, CollectionSource& source);

private:
    struct Placement
    {
        CollectionShape shape;
        float row_pitch = 1;
    };

    void navigate(const Placement& placement, CollectionLayout layout, CollectionSource& source,
                  CollectionEvents& events);
    void find_as_you_type(CollectionSource& source, CollectionEvents& events);
    void scroll_cursor_into_view(const Placement& placement);
    void draw_items(const CollectionOptions& options, const Placement& placement, CollectionSource& source,
                    CollectionEvents& events);
    void apply_pointer(std::size_t index, const Interaction& interaction, CollectionEvents& events);
    void finish_rename(std::size_t index, RenameResult result, std::string_view label, CollectionEvents& events);

    CollectionSelection selection_;
    std::optional<StringId> rename_id_;
    std::string rename_draft_;
    RenameSelection rename_selection_ = RenameSelection::All;
    bool rename_focus_requested_ = false;
    bool focus_requested_ = false;
    bool scroll_to_cursor_ = false;
    bool scroll_to_top_requested_ = false;
    std::string typed_prefix_;
    double last_typed_time_ = 0;
};
}
