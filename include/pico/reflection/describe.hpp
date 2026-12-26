#pragma once

#include <pico/reflection/field_hints.hpp>
#include <pico/reflection/type_tag.hpp>

#include <array>
#include <cstddef>
#include <string_view>
#include <tuple>
#include <type_traits>

namespace pico::reflect
{

namespace detail
{
template <class MemberPointer> struct MemberPointerTraits;

template <class Owner, class Value> struct MemberPointerTraits<Value Owner::*>
{
    using owner_type = Owner;
    using value_type = Value;
};
}

template <auto Member> struct FieldDescription
{
    using owner_type = typename detail::MemberPointerTraits<decltype(Member)>::owner_type;
    using value_type = typename detail::MemberPointerTraits<decltype(Member)>::value_type;
    static constexpr auto member = Member;

    std::string_view name;
    FieldHints hints;

    [[nodiscard]] static constexpr value_type& value_in(owner_type& object) noexcept { return object.*Member; }
    [[nodiscard]] static constexpr const value_type& value_in(const owner_type& object) noexcept
    {
        return object.*Member;
    }
};

template <class T, class... Fields> struct TypeDescription
{
    using type = T;

    std::string_view name;
    TypeHints hints;
    std::tuple<Fields...> fields;
};

template <class Enum> struct Enumerator
{
    Enum value;
    std::string_view name;
    std::string_view former_name = {};
};

template <class Enum, std::size_t Count> struct EnumDescription
{
    using type = Enum;

    std::string_view name;
    std::array<Enumerator<Enum>, Count> enumerators;
};

template <auto Member>
[[nodiscard]] constexpr FieldDescription<Member> field(std::string_view name, FieldHints hints = {}) noexcept
{
    return {name, hints};
}

template <class T, class... Fields>
[[nodiscard]] constexpr TypeDescription<T, Fields...> type(std::string_view name, TypeHints hints, Fields... fields)
{
    static_assert((std::is_same_v<typename Fields::owner_type, T> && ...),
                  "Every field must be a member of the described type");
    return {name, hints, std::tuple<Fields...>(fields...)};
}

template <class Enum, std::size_t Count>
    requires std::is_enum_v<Enum>
[[nodiscard]] constexpr EnumDescription<Enum, Count> enumeration(std::string_view name,
                                                                 const Enumerator<Enum> (&enumerators)[Count])
{
    return {name, std::to_array(enumerators)};
}

template <class T>
concept Reflected = requires { describe(type_tag<T>); };
template <class T>
concept ReflectedEnum = Reflected<T> && std::is_enum_v<T>;
template <class T>
concept ReflectedStruct = Reflected<T> && std::is_class_v<T>;

template <Reflected T> inline constexpr auto description_of = describe(type_tag<T>);

template <ReflectedEnum Enum> inline constexpr auto enumerators_of = description_of<Enum>.enumerators;

template <ReflectedEnum Enum> [[nodiscard]] constexpr std::string_view name_of(Enum value) noexcept
{
    for (const auto& enumerator : enumerators_of<Enum>)
    {
        if (enumerator.value == value)
        {
            return enumerator.name;
        }
    }
    return {};
}

template <ReflectedStruct T, class Visit> constexpr void for_each_field(Visit&& visit)
{
    std::apply([&](const auto&... fields) { (visit(fields), ...); }, description_of<T>.fields);
}

}
