#pragma once

#include <pico/core/api.hpp>
#include <pico/reflection/type_info.hpp>

namespace pico::reflect
{

class PICO_API ReflectedValue
{
public:
    ReflectedValue() = default;
    explicit ReflectedValue(const TypeInfo& type);
    ReflectedValue(const TypeInfo& type, const void* source);
    ~ReflectedValue();

    ReflectedValue(const ReflectedValue& other);
    ReflectedValue& operator=(const ReflectedValue& other);
    ReflectedValue(ReflectedValue&& other) noexcept;
    ReflectedValue& operator=(ReflectedValue&& other) noexcept;

    [[nodiscard]] const TypeInfo* type() const noexcept { return type_; }
    [[nodiscard]] void* data() noexcept { return storage_; }
    [[nodiscard]] const void* data() const noexcept { return storage_; }
    explicit operator bool() const noexcept { return storage_ != nullptr; }

private:
    [[nodiscard]] static void* allocate(const TypeInfo& type);
    void release() noexcept;

    const TypeInfo* type_ = nullptr;
    void* storage_ = nullptr;
};

}
