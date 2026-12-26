#pragma once

#include <vector>

namespace pico::detail
{

template <class T> class Declaration;

template <class T> inline constinit const Declaration<T>* newest_declaration = nullptr;

template <class T> class Declaration
{
public:
    explicit Declaration(const T& value) noexcept : value_(value), next_(newest_declaration<T>)
    {
        newest_declaration<T> = this;
    }

    [[nodiscard]] const T& value() const noexcept { return value_; }
    [[nodiscard]] const Declaration* next() const noexcept { return next_; }

private:
    T value_;
    const Declaration* next_;
};

template <class T> [[nodiscard]] std::vector<T> declared_values()
{
    std::vector<T> values;
    for (const auto* declaration = newest_declaration<T>; declaration; declaration = declaration->next())
    {
        values.push_back(declaration->value());
    }
    return values;
}

}
