#pragma once

#include <string>
#include <vector>

namespace pico
{

struct MissingComponent
{
    std::string name;
    std::string json;

    bool operator==(const MissingComponent&) const = default;
};

struct MissingField
{
    std::string component;
    std::string name;
    std::string json;

    bool operator==(const MissingField&) const = default;
};

struct MissingComponents
{
    std::vector<MissingComponent> components;
    std::vector<MissingField> fields;

    [[nodiscard]] bool empty() const noexcept { return components.empty() && fields.empty(); }
};

}
