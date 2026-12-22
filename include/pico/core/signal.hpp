#pragma once

#include <pico/core/assert.hpp>

#include <algorithm>
#include <cstdint>
#include <functional>
#include <memory>
#include <utility>
#include <vector>

namespace pico
{

namespace detail
{
struct SignalStorageBase
{
    virtual ~SignalStorageBase() = default;
    virtual void remove(std::uint32_t id) = 0;
};
}

class Subscription
{
public:
    Subscription() = default;
    ~Subscription() { reset(); }

    Subscription(const Subscription&) = delete;
    Subscription& operator=(const Subscription&) = delete;
    Subscription(Subscription&& other) noexcept : storage_(std::move(other.storage_)), id_(std::exchange(other.id_, 0))
    {
    }
    Subscription& operator=(Subscription&& other) noexcept
    {
        if (this != &other)
        {
            reset();
            storage_ = std::move(other.storage_);
            id_ = std::exchange(other.id_, 0);
        }
        return *this;
    }

    void reset()
    {
        if (const auto storage = storage_.lock())
        {
            storage->remove(id_);
        }
        storage_.reset();
        id_ = 0;
    }

    [[nodiscard]] bool connected() const noexcept { return id_ != 0 && !storage_.expired(); }

private:
    template <class...> friend class Signal;

    Subscription(std::weak_ptr<detail::SignalStorageBase> storage, std::uint32_t id) noexcept
        : storage_(std::move(storage)), id_(id)
    {
    }

    std::weak_ptr<detail::SignalStorageBase> storage_;
    std::uint32_t id_ = 0;
};

template <class... Args> class Signal
{
public:
    using Callback = std::function<void(Args...)>;

    Signal() = default;
    Signal(const Signal&) = delete;
    Signal& operator=(const Signal&) = delete;

    [[nodiscard]] Subscription connect(Callback callback)
    {
        PICO_ASSERT(callback != nullptr, "Signal::connect() needs a callback");
        Storage& storage = *storage_;
        const auto id = storage.next_id++;
        (storage.emit_depth > 0 ? storage.pending : storage.entries).push_back({id, std::move(callback)});
        return Subscription(storage_, id);
    }

    void emit(Args... args)
    {
        Storage& storage = *storage_;
        if (storage.entries.empty())
        {
            return;
        }
        ++storage.emit_depth;
        for (std::size_t i = 0; i < storage.entries.size(); ++i)
        {
            if (!storage.entries[i].removed)
            {
                storage.entries[i].callback(args...);
            }
        }
        if (--storage.emit_depth == 0)
        {
            storage.flush();
        }
    }

private:
    struct Entry
    {
        std::uint32_t id;
        Callback callback;
        bool removed = false;
    };

    struct Storage final : detail::SignalStorageBase
    {
        std::vector<Entry> entries;
        std::vector<Entry> pending;
        std::uint32_t next_id = 1;
        int emit_depth = 0;
        bool has_removed = false;

        void remove(std::uint32_t id) override
        {
            for (auto* list : {&entries, &pending})
            {
                const auto it = std::ranges::find(*list, id, &Entry::id);
                if (it == list->end())
                {
                    continue;
                }
                if (emit_depth > 0)
                {
                    it->removed = true;
                    has_removed = true;
                }
                else
                {
                    list->erase(it);
                }
                return;
            }
        }

        void flush()
        {
            if (has_removed)
            {
                std::erase_if(entries, [](const Entry& entry) { return entry.removed; });
                std::erase_if(pending, [](const Entry& entry) { return entry.removed; });
                has_removed = false;
            }
            for (auto& entry : pending)
            {
                entries.push_back(std::move(entry));
            }
            pending.clear();
        }
    };

    std::shared_ptr<Storage> storage_ = std::make_shared<Storage>();
};

}
