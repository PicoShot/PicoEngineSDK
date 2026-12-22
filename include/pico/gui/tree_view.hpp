#pragma once

#include <pico/core/api.hpp>
#include <pico/gui/transfer.hpp>

#include <cstdint>
#include <functional>
#include <optional>
#include <span>
#include <string>
#include <string_view>
#include <unordered_set>
#include <unordered_map>
#include <vector>

namespace pico::gui
{
using TreeId = std::uint64_t;
struct TreeNode
{
    TreeId id;
    std::size_t depth;
};
struct TreeItem
{
    std::string_view label;
    const char* icon = nullptr;
    std::optional<bool> visible{};
};
struct TreeEdit
{
    enum class Kind
    {
        None,
        Rename,
        Visibility,
        Move,
        ExternalDrop
    };
    Kind kind{};
    std::size_t index{};
    std::optional<std::size_t> parent;
    std::string name;
    std::optional<std::size_t> before;
};
struct TreeExternalDrop
{
    bool active = false;
    const char* root_label = "Add to root";
    std::function<bool(DropMark mark, float indent)> receive;
};
class PICO_API TreeView
{
public:
    void assign(std::span<const TreeNode> nodes);
    void expand_all(bool open);
    void select(std::size_t index, bool additive = false, bool range = false);
    void set_selection(std::span<const TreeId> ids);
    void reveal(TreeId id);
    void clear_selection() noexcept
    {
        selection_.clear();
        primary_.reset();
        anchor_.reset();
    }
    bool selected(TreeId id) const { return selection_.contains(id); }
    bool locked(TreeId id) const { return locks_.contains(id); }
    std::size_t selection_size() const { return selection_.size(); }
    std::optional<std::size_t> primary() const { return primary_; }
    bool can_move(std::size_t index, std::optional<std::size_t> parent) const;
    void remember_order(const TreeEdit& move);
    bool has_custom_order() const { return !ranks_.empty(); }
    std::size_t sibling_rank(TreeId id) const;
    TreeEdit draw(const char* key, const std::function<TreeItem(std::size_t)>& describe,
                  const TreeExternalDrop& external = {});

private:
    struct Node
    {
        TreeNode item;
        std::size_t end;
        std::optional<std::size_t> parent;
    };
    std::optional<std::size_t> find(TreeId id) const;
    void rebuild();
    void fold(std::size_t index, bool open);
    void navigate();
    void row(std::size_t index, TreeItem item, float height, const TreeExternalDrop& external, TreeEdit& edit);
    void rename(std::size_t index, TreeItem item);
    void root_target(float width, float height, const TreeExternalDrop& external, TreeEdit& edit);
    void root_band(float width, float height, const char* label);
    bool valid_parent(std::size_t index, std::optional<std::size_t> parent) const;
    void drop(std::optional<std::size_t> parent, TreeEdit& edit);
    void drop_external(std::optional<std::size_t> parent, const TreeExternalDrop& external, TreeEdit& edit);
    std::unordered_map<TreeId, std::size_t> ranks_;
    std::vector<Node> nodes_;
    std::vector<std::size_t> rows_;
    std::unordered_set<TreeId> expanded_, selection_, locks_;
    std::optional<std::size_t> primary_, anchor_, editing_, folding_, scroll_target_;
    float progress_ = 1;
    bool dirty_ = true, focus_edit_ = false;
    std::string buffer_;
};
}
