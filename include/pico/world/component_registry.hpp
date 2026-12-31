#pragma once

#include <pico/core/api.hpp>
#include <pico/reflection/type_registry.hpp>
#include <pico/world/detail/world_access.hpp>
#include <pico/world/world.hpp>

#include <cstdint>
#include <deque>
#include <string_view>
#include <type_traits>

namespace pico
{

enum class UnknownFields : std::uint8_t
{
    REJECT,
    KEEP,
};

struct ComponentInfo
{
    const reflect::TypeInfo* type = nullptr;
    bool removable = true;
    UnknownFields unknown_fields = UnknownFields::REJECT;
    bool (*has)(const Entity& entity) = nullptr;
    void (*read)(const Entity& entity, void* destination) = nullptr;
    void (*write)(Entity& entity, const void* source) = nullptr;
    void (*add)(Entity& entity, const void* source) = nullptr;
    void (*add_default)(Entity& entity) = nullptr;
    void (*remove)(Entity& entity) = nullptr;

    [[nodiscard]] bool addable() const noexcept { return add_default != nullptr; }

    void add_or_write(Entity& entity, const void* source) const
    {
        const auto set = add && !has(entity) ? add : write;
        set(entity, source);
    }
};

class PICO_API ComponentRegistry
{
public:
    struct Checkpoint
    {
        std::size_t components = 0;
        std::size_t hidden_states = 0;
        reflect::TypeRegistry::Checkpoint types;
    };

    explicit ComponentRegistry(reflect::TypeRegistry& types) noexcept : types_(types) {}

    ComponentRegistry(const ComponentRegistry&) = delete;
    ComponentRegistry& operator=(const ComponentRegistry&) = delete;

    template <reflect::ReflectedStruct T>
    const ComponentInfo& register_component(UnknownFields unknown_fields = UnknownFields::REJECT);

    template <reflect::ReflectedStruct T> void register_hidden_state();

    template <reflect::ReflectedStruct T> const reflect::TypeInfo& register_data_type()
    {
        return types_.register_type<T>();
    }

    [[nodiscard]] Checkpoint checkpoint() const noexcept
    {
        return {components_.size(), hidden_states_.size(), types_.checkpoint()};
    }
    void roll_back(const Checkpoint& checkpoint);

    [[nodiscard]] const ComponentInfo* find(reflect::TypeId id) const noexcept;
    [[nodiscard]] const ComponentInfo* find_saved(std::string_view saved_name) const noexcept;
    [[nodiscard]] const std::deque<ComponentInfo>& components() const noexcept { return components_; }
    [[nodiscard]] const ComponentInfo* find_hidden_state(std::string_view saved_name) const noexcept;
    [[nodiscard]] const std::deque<ComponentInfo>& hidden_states() const noexcept { return hidden_states_; }
    [[nodiscard]] const reflect::TypeRegistry& types() const noexcept { return types_; }

private:
    reflect::TypeRegistry& types_;
    std::deque<ComponentInfo> components_;
    std::deque<ComponentInfo> hidden_states_;
};

template <reflect::ReflectedStruct T>
const ComponentInfo& ComponentRegistry::register_component(UnknownFields unknown_fields)
{
    static_assert(!detail::engine_managed<T> || std::is_same_v<T, Transform>,
                  "Engine-managed components other than Transform cannot be exposed as components");

    if (const auto* existing = find(reflect::TypeRegistry::id_of<T>()))
    {
        return *existing;
    }

    ComponentInfo info;
    info.type = &types_.register_type<T>();
    info.unknown_fields = unknown_fields;
    info.has = [](const Entity& entity) { return entity.has<T>(); };
    if constexpr (std::is_same_v<T, Transform>)
    {
        info.removable = false;
        info.read = [](const Entity& entity, void* destination)
        { *static_cast<Transform*>(destination) = entity.transform(); };
        info.write = [](Entity& entity, const void* source)
        { entity.set_transform(*static_cast<const Transform*>(source)); };
    }
    else
    {
        info.read = [](const Entity& entity, void* destination) { *static_cast<T*>(destination) = entity.get<T>(); };
        info.write = [](Entity& entity, const void* source) { entity.replace<T>(*static_cast<const T*>(source)); };
        info.add = [](Entity& entity, const void* source) { entity.add<T>(*static_cast<const T*>(source)); };
        info.add_default = [](Entity& entity) { entity.add<T>(); };
        info.remove = [](Entity& entity) { entity.remove<T>(); };
    }
    return components_.emplace_back(info);
}

template <reflect::ReflectedStruct T> void ComponentRegistry::register_hidden_state()
{
    static_assert(detail::engine_managed<T>, "Only the engine may keep state that is not a visible component");

    ComponentInfo info;
    info.type = &types_.register_type<T>();
    if (find_hidden_state(info.type->name))
    {
        return;
    }
    info.has = [](const Entity& entity) { return entity.has<T>(); };
    info.read = [](const Entity& entity, void* destination) { *static_cast<T*>(destination) = entity.get<T>(); };
    info.write = [](Entity& entity, const void* source)
    {
        detail::WorldAccess::registry(entity.world())
            .template emplace_or_replace<T>(entity.handle(), *static_cast<const T*>(source));
    };
    hidden_states_.push_back(info);
}

}
