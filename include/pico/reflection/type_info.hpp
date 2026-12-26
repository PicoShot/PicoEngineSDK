#pragma once

#include <pico/assets/asset_ref.hpp>
#include <pico/core/api.hpp>
#include <pico/reflection/field_hints.hpp>
#include <pico/reflection/field_kind.hpp>
#include <pico/reflection/type_id.hpp>

#include <cstddef>
#include <cstdint>
#include <string>
#include <span>
#include <string_view>
#include <vector>

namespace pico::reflect
{

struct TypeInfo;

struct EnumeratorInfo
{
    std::int64_t value = 0;
    std::string_view name;
    std::string_view former_name;
};

struct EnumInfo
{
    TypeId id;
    TypeId native_id;
    std::string_view name;
    std::vector<EnumeratorInfo> enumerators;
    std::int64_t (*read)(const void* value) = nullptr;
    void (*write)(void* value, std::int64_t enumerator_value) = nullptr;

    [[nodiscard]] PICO_API const EnumeratorInfo* find(std::int64_t value) const noexcept;
    [[nodiscard]] PICO_API const EnumeratorInfo* find(std::string_view enumerator_name) const noexcept;
    [[nodiscard]] PICO_API const EnumeratorInfo* find_saved(std::string_view saved_name) const noexcept;
};

struct FieldInfo
{
    std::string_view name;
    std::string display_name;
    FieldKind kind = FieldKind::BOOL;
    FieldHints hints;
    const TypeInfo* object_type = nullptr;
    const EnumInfo* enum_info = nullptr;
    AssetRefType asset_type{};
    void* (*address)(void* object) = nullptr;

    [[nodiscard]] void* value_in(void* object) const noexcept { return address(object); }
    [[nodiscard]] const void* value_in(const void* object) const noexcept { return address(const_cast<void*>(object)); }

    template <class Value> [[nodiscard]] Value& as(void* object) const noexcept
    {
        return *static_cast<Value*>(value_in(object));
    }

    template <class Value> [[nodiscard]] const Value& as(const void* object) const noexcept
    {
        return *static_cast<const Value*>(value_in(object));
    }
};

struct TypeInfo
{
    TypeId id;
    TypeId native_id;
    std::string_view name;
    std::string display_name;
    std::string_view category;
    std::string_view former_name;
    std::span<const std::string_view> removed_fields;
    bool remembered = false;
    bool remembered_with_transform = false;
    std::size_t size = 0;
    std::size_t alignment = 0;
    std::vector<FieldInfo> fields;
    void (*construct_default)(void* destination) = nullptr;
    void (*construct_copy)(void* destination, const void* source) = nullptr;
    void (*assign_copy)(void* destination, const void* source) = nullptr;
    void (*destroy)(void* object) = nullptr;

    [[nodiscard]] PICO_API const FieldInfo* find_field(std::string_view field_name) const noexcept;
    [[nodiscard]] PICO_API const FieldInfo* find_renamed_field(std::string_view old_name) const noexcept;
    [[nodiscard]] PICO_API const FieldInfo* enabled_field() const noexcept;
};

}
