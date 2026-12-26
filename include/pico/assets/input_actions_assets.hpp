#pragma once

#include <pico/assets/detail/editable_assets.hpp>
#include <pico/core/api.hpp>
#include <pico/core/result.hpp>
#include <pico/input/input_actions_document.hpp>

#include <cstdint>
#include <string_view>

namespace pico
{

class AssetManager;
class FileSystem;

[[nodiscard]] PICO_API Result<InputActionsDocument> read_input_actions(const FileSystem& files,
                                                                       std::string_view virtual_path);
[[nodiscard]] PICO_API Result<> write_input_actions(FileSystem& files, std::string_view virtual_path,
                                                    const InputActionsDocument& document);

class PICO_API InputActionsAssets
{
public:
    InputActionsAssets(FileSystem& files, const AssetManager& assets) noexcept;

    [[nodiscard]] const InputActionsDocument* find(AssetId actions) { return documents_.find(actions); }
    [[nodiscard]] std::uint64_t revision() { return documents_.revision(); }

    [[nodiscard]] Result<> update(AssetId actions, const InputActionsDocument& document);
    [[nodiscard]] Result<> save(AssetId actions) { return documents_.save(actions); }

private:
    detail::EditableAssets<InputActionsDocument> documents_;
};

}
