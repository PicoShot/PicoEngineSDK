#pragma once

#include <pico/core/api.hpp>
#include <pico/core/result.hpp>

#include <concepts>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <string>
#include <string_view>
#include <type_traits>
#include <type_traits>
#include <utility>

namespace pico
{

class JsonArray;
class JsonObject;

namespace detail
{
struct JsonNode
{
    const void* document = nullptr;
    std::size_t index = 0;

    bool operator==(const JsonNode&) const = default;
};
}

class PICO_API JsonValue
{
public:
    JsonValue() = default;
    explicit JsonValue(detail::JsonNode node) noexcept : node_(node) {}

    [[nodiscard]] bool exists() const noexcept { return node_.document != nullptr; }
    [[nodiscard]] JsonValue operator[](std::string_view key) const;
    [[nodiscard]] std::string to_json() const;

    [[nodiscard]] bool read(bool& value) const;
    [[nodiscard]] bool read(std::int64_t& value) const;
    [[nodiscard]] bool read(std::uint64_t& value) const;
    [[nodiscard]] bool read(double& value) const;
    [[nodiscard]] bool read(float& value) const;
    [[nodiscard]] bool read(std::string_view& value) const;
    [[nodiscard]] bool read(std::string& value) const;
    [[nodiscard]] bool read(JsonObject& value) const;
    [[nodiscard]] bool read(JsonArray& value) const;

    template <std::integral Integer> [[nodiscard]] bool read(Integer& value) const
    {
        using Widest = std::conditional_t<std::signed_integral<Integer>, std::int64_t, std::uint64_t>;
        Widest number = 0;
        if (!read(number) || !std::in_range<Integer>(number))
        {
            return false;
        }
        value = static_cast<Integer>(number);
        return true;
    }

private:
    detail::JsonNode node_;
};

struct JsonField
{
    std::string_view key;
    JsonValue value;
};

class PICO_API JsonObject
{
public:
    class PICO_API Iterator
    {
    public:
        using value_type = JsonField;
        using difference_type = std::ptrdiff_t;

        Iterator() = default;
        explicit Iterator(detail::JsonNode node) noexcept : node_(node) {}

        [[nodiscard]] JsonField operator*() const;
        Iterator& operator++();
        Iterator operator++(int)
        {
            auto previous = *this;
            ++*this;
            return previous;
        }
        bool operator==(const Iterator&) const = default;

    private:
        detail::JsonNode node_;
    };

    JsonObject() = default;
    explicit JsonObject(detail::JsonNode node) noexcept : node_(node) {}

    [[nodiscard]] JsonValue operator[](std::string_view key) const;
    [[nodiscard]] bool contains(std::string_view key) const { return (*this)[key].exists(); }
    [[nodiscard]] std::size_t size() const;
    [[nodiscard]] Iterator begin() const;
    [[nodiscard]] Iterator end() const;

private:
    detail::JsonNode node_;
};

class PICO_API JsonArray
{
public:
    class PICO_API Iterator
    {
    public:
        using value_type = JsonValue;
        using difference_type = std::ptrdiff_t;

        Iterator() = default;
        explicit Iterator(detail::JsonNode node) noexcept : node_(node) {}

        [[nodiscard]] JsonValue operator*() const { return JsonValue(node_); }
        Iterator& operator++();
        Iterator operator++(int)
        {
            auto previous = *this;
            ++*this;
            return previous;
        }
        bool operator==(const Iterator&) const = default;

    private:
        detail::JsonNode node_;
    };

    JsonArray() = default;
    explicit JsonArray(detail::JsonNode node) noexcept : node_(node) {}

    [[nodiscard]] std::size_t size() const;
    [[nodiscard]] Iterator begin() const;
    [[nodiscard]] Iterator end() const;

private:
    detail::JsonNode node_;
};

class PICO_API JsonDocument
{
public:
    [[nodiscard]] static Result<JsonDocument> parse(std::string_view text);

    JsonDocument(JsonDocument&&) noexcept;
    JsonDocument& operator=(JsonDocument&&) noexcept;
    ~JsonDocument();

    [[nodiscard]] JsonValue root() const noexcept { return root_; }

private:
    struct Storage;
    explicit JsonDocument(std::unique_ptr<Storage> storage) noexcept;

    std::unique_ptr<Storage> storage_;
    JsonValue root_;
};

}
