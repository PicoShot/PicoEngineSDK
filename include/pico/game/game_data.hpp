#pragma once

#include <pico/core/api.hpp>
#include <pico/core/assert.hpp>
#include <pico/reflection/reflected_value.hpp>
#include <pico/reflection/type_registry.hpp>

#include <span>
#include <vector>

namespace pico
{

class PICO_API GameData
{
public:
    GameData() = default;
    GameData(const GameData&) = delete;
    GameData& operator=(const GameData&) = delete;

    template <reflect::ReflectedStruct T> [[nodiscard]] T& get();

    void reset_to_defaults(std::span<const reflect::TypeInfo* const> types);
    void clear() noexcept { values_.clear(); }
    [[nodiscard]] std::span<reflect::ReflectedValue> values() noexcept { return values_; }

private:
    [[nodiscard]] void* find(reflect::TypeId type) noexcept;

    std::vector<reflect::ReflectedValue> values_;
};

template <reflect::ReflectedStruct T> T& GameData::get()
{
    void* value = find(reflect::TypeRegistry::id_of<T>());
    if (!value)
    {
        PICO_PANIC("The game data '{}' is not registered. Add game.data<{}>() to register_game",
                   reflect::description_of<T>.name, reflect::description_of<T>.name);
    }
    return *static_cast<T*>(value);
}

}
