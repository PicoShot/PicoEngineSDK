#pragma once

#include <pico/core/api.hpp>
#include <pico/core/assert.hpp>
#include <pico/reflection/describe.hpp>
#include <pico/reflection/detail/field_kind_deduction.hpp>
#include <pico/reflection/display_name.hpp>
#include <pico/reflection/type_id.hpp>
#include <pico/reflection/type_info.hpp>

#include <cstdint>
#include <memory>
#include <string>
#include <string_view>
#include <unordered_map>
#include <vector>

namespace pico::reflect
{

class PICO_API TypeRegistry
{
public:
    struct Checkpoint
    {
        std::size_t types = 0;
        std::size_t enums = 0;
    };

    TypeRegistry() = default;

    TypeRegistry(const TypeRegistry&) = delete;
    TypeRegistry& operator=(const TypeRegistry&) = delete;

    template <ReflectedStruct T> const TypeInfo& register_type();
    template <ReflectedEnum Enum> const EnumInfo& register_enum();

    template <Reflected T> [[nodiscard]] static constexpr TypeId id_of() noexcept
    {
        return type_id_from_name(description_of<T>.name);
    }

    [[nodiscard]] Checkpoint checkpoint() const noexcept { return {types_.size(), enums_.size()}; }
    void roll_back(const Checkpoint& checkpoint);

    template <ReflectedStruct T> [[nodiscard]] bool is_name_taken() const noexcept;

    [[nodiscard]] const TypeInfo* find_type(TypeId id) const noexcept;
    [[nodiscard]] const TypeInfo* find_type(std::string_view name) const noexcept;
    [[nodiscard]] const EnumInfo* find_enum(TypeId id) const noexcept;
    [[nodiscard]] const EnumInfo* find_enum(std::string_view name) const noexcept;
    [[nodiscard]] std::size_t type_count() const noexcept { return types_.size(); }
    [[nodiscard]] std::size_t enum_count() const noexcept { return enums_.size(); }

private:
    TypeInfo& insert_type(std::unique_ptr<TypeInfo> type);
    static void validate_field_references(const TypeInfo& type);
    const EnumInfo& insert_enum(std::unique_ptr<EnumInfo> enumeration);
    template <class Field> [[nodiscard]] FieldInfo make_field_info(const Field& field);

    std::vector<std::unique_ptr<TypeInfo>> types_;
    std::vector<std::unique_ptr<EnumInfo>> enums_;
    std::unordered_map<TypeId, TypeInfo*, TypeIdHash> types_by_id_;
    std::unordered_map<TypeId, EnumInfo*, TypeIdHash> enums_by_id_;
};

template <ReflectedStruct T> bool TypeRegistry::is_name_taken() const noexcept
{
    const auto* existing = find_type(id_of<T>());
    return find_enum(id_of<T>()) || (existing && existing->native_id != native_type_id<T>());
}

template <ReflectedStruct T> const TypeInfo& TypeRegistry::register_type()
{
    if (const auto* existing = find_type(id_of<T>()))
    {
        PICO_ASSERT(existing->native_id == native_type_id<T>(), "Two reflected types share a name");
        return *existing;
    }

    const auto& description = description_of<T>;
    auto type = std::make_unique<TypeInfo>();
    type->id = id_of<T>();
    type->native_id = native_type_id<T>();
    type->name = description.name;
    type->display_name = description.hints.display_name.empty() ? make_display_name(description.name)
                                                                : std::string(description.hints.display_name);
    type->category = description.hints.category;
    type->former_name = description.hints.former_name;
    type->removed_fields = description.hints.removed_fields;
    type->remembered = description.hints.remembered;
    type->remembered_with_transform = description.hints.remembered_with_transform;
    type->size = sizeof(T);
    type->alignment = alignof(T);
    type->construct_default = [](void* destination) { std::construct_at(static_cast<T*>(destination)); };
    type->construct_copy = [](void* destination, const void* source)
    { std::construct_at(static_cast<T*>(destination), *static_cast<const T*>(source)); };
    type->assign_copy = [](void* destination, const void* source)
    { *static_cast<T*>(destination) = *static_cast<const T*>(source); };
    type->destroy = [](void* object) { std::destroy_at(static_cast<T*>(object)); };

    auto& registered = insert_type(std::move(type));
    for_each_field<T>([&](const auto& field) { registered.fields.push_back(make_field_info(field)); });
    validate_field_references(registered);
    return registered;
}

template <ReflectedEnum Enum> const EnumInfo& TypeRegistry::register_enum()
{
    if (const auto* existing = find_enum(id_of<Enum>()))
    {
        PICO_ASSERT(existing->native_id == native_type_id<Enum>(), "Two reflected enums share a name");
        return *existing;
    }

    const auto& description = description_of<Enum>;
    auto enumeration = std::make_unique<EnumInfo>();
    enumeration->id = id_of<Enum>();
    enumeration->native_id = native_type_id<Enum>();
    enumeration->name = description.name;
    for (const auto& enumerator : description.enumerators)
    {
        enumeration->enumerators.push_back(
            {static_cast<std::int64_t>(enumerator.value), enumerator.name, enumerator.former_name});
    }
    enumeration->read = [](const void* value) { return static_cast<std::int64_t>(*static_cast<const Enum*>(value)); };
    enumeration->write = [](void* value, std::int64_t enumerator_value)
    { *static_cast<Enum*>(value) = static_cast<Enum>(enumerator_value); };
    return insert_enum(std::move(enumeration));
}

template <class Field> FieldInfo TypeRegistry::make_field_info(const Field& field)
{
    using Owner = typename Field::owner_type;
    using Value = typename Field::value_type;

    FieldInfo info;
    info.name = field.name;
    info.display_name =
        field.hints.display_name.empty() ? make_display_name(field.name) : std::string(field.hints.display_name);
    info.kind = detail::field_kind_of<Value>();
    info.hints = field.hints;
    info.address = [](void* object) -> void* { return std::addressof(static_cast<Owner*>(object)->*Field::member); };
    if constexpr (IS_ASSET_REF<Value>)
    {
        info.asset_type = Value::TYPE;
        info.address = [](void* object) -> void*
        { return std::addressof((static_cast<Owner*>(object)->*Field::member).id); };
    }
    else if constexpr (ReflectedEnum<Value>)
    {
        info.enum_info = &register_enum<Value>();
    }
    else if constexpr (ReflectedStruct<Value>)
    {
        info.object_type = &register_type<Value>();
    }
    return info;
}

}
