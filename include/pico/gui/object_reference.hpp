#pragma once

#include <pico/core/api.hpp>
#include <pico/gui/core/types.hpp>
#include <pico/gui/transfer.hpp>
#include <optional>
#include <string_view>

namespace pico::gui
{
struct ObjectInfo
{
    std::string_view name;
    const char* icon = nullptr;
};

struct ReferenceOptions
{
    const char* placeholder = "None";
    Length width{};
};

enum class ReferenceAction
{
    None,
    Pick,
    Reveal,
    Assigned,
    Cleared
};

namespace detail
{
PICO_API ReferenceAction reference_field(const char* label, const ObjectInfo* object, bool assigned,
                                         ReferenceOptions options, StringId kind, std::span<std::byte> candidate,
                                         bool allowed);
}

template <StringId Kind, class T>
ReferenceAction object_reference(const char* label, std::optional<T>& value, Payload<Kind, T> payload, auto&& resolve,
                                 ReferenceOptions options = {})
{
    std::optional<ObjectInfo> object;
    if (value)
        object = resolve(*value);
    T candidate{};
    const bool allowed = payload.inspect(candidate) && resolve(candidate).has_value();
    auto action = detail::reference_field(label, object ? &*object : nullptr, value.has_value(), options, Kind,
                                          std::as_writable_bytes(std::span(&candidate, 1)), allowed);
    if (action == ReferenceAction::Assigned)
        value = candidate;
    else if (action == ReferenceAction::Cleared)
        value.reset();
    return action;
}
}
