#pragma once

#include <pico/assets/asset_ref.hpp>
#include <pico/math/types.hpp>
#include <pico/reflection/describe.hpp>
#include <pico/reflection/field_kind.hpp>

#include <cstdint>
#include <string>
#include <type_traits>

namespace pico
{
class Entity;
}

namespace pico::reflect::detail
{

template <class> inline constexpr bool unsupported_field_type = false;

template <class Value> [[nodiscard]] consteval FieldKind field_kind_of()
{
    if constexpr (std::is_same_v<Value, bool>)
    {
        return FieldKind::BOOL;
    }
    else if constexpr (std::is_same_v<Value, std::int32_t>)
    {
        return FieldKind::INT32;
    }
    else if constexpr (std::is_same_v<Value, std::uint32_t>)
    {
        return FieldKind::UINT32;
    }
    else if constexpr (std::is_same_v<Value, float>)
    {
        return FieldKind::FLOAT;
    }
    else if constexpr (std::is_same_v<Value, Vec2>)
    {
        return FieldKind::VEC2;
    }
    else if constexpr (std::is_same_v<Value, Vec3>)
    {
        return FieldKind::VEC3;
    }
    else if constexpr (std::is_same_v<Value, Vec4>)
    {
        return FieldKind::VEC4;
    }
    else if constexpr (std::is_same_v<Value, Quat>)
    {
        return FieldKind::QUAT;
    }
    else if constexpr (std::is_same_v<Value, std::string>)
    {
        return FieldKind::STRING;
    }
    else if constexpr (IS_ASSET_REF<Value>)
    {
        return FieldKind::ASSET;
    }
    else if constexpr (std::is_same_v<Value, Entity>)
    {
        return FieldKind::ENTITY;
    }
    else if constexpr (ReflectedEnum<Value>)
    {
        return FieldKind::ENUM;
    }
    else if constexpr (ReflectedStruct<Value>)
    {
        return FieldKind::OBJECT;
    }
    else
    {
        static_assert(unsupported_field_type<Value>,
                      "Field type is not reflectable: use a supported value type, or describe() the type");
    }
}

}
