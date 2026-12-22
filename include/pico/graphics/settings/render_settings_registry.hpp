#pragma once

#include <pico/core/api.hpp>
#include <pico/reflection/type_registry.hpp>

#include <deque>

namespace pico
{

class Renderer;

struct RenderSettingsInfo
{
    const reflect::TypeInfo* type = nullptr;
    void (*read)(const Renderer& renderer, void* destination) = nullptr;
    void (*write)(Renderer& renderer, const void* source) = nullptr;
};

class PICO_API RenderSettingsRegistry
{
public:
    explicit RenderSettingsRegistry(reflect::TypeRegistry& types) noexcept : types_(types) {}

    RenderSettingsRegistry(const RenderSettingsRegistry&) = delete;
    RenderSettingsRegistry& operator=(const RenderSettingsRegistry&) = delete;

    template <reflect::ReflectedStruct Settings, auto Getter, auto Setter>
    const RenderSettingsInfo& register_settings();

    [[nodiscard]] const RenderSettingsInfo* find(reflect::TypeId id) const noexcept;
    [[nodiscard]] const std::deque<RenderSettingsInfo>& settings() const noexcept { return settings_; }

private:
    reflect::TypeRegistry& types_;
    std::deque<RenderSettingsInfo> settings_;
};

template <reflect::ReflectedStruct Settings, auto Getter, auto Setter>
const RenderSettingsInfo& RenderSettingsRegistry::register_settings()
{
    if (const auto* existing = find(reflect::TypeRegistry::id_of<Settings>()))
    {
        return *existing;
    }

    RenderSettingsInfo info;
    info.type = &types_.register_type<Settings>();
    info.read = [](const Renderer& renderer, void* destination)
    { *static_cast<Settings*>(destination) = (renderer.*Getter)(); };
    info.write = [](Renderer& renderer, const void* source)
    { (renderer.*Setter)(*static_cast<const Settings*>(source)); };
    return settings_.emplace_back(info);
}

}
