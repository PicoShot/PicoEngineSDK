#pragma once

#include <memory>
#include <optional>
#include <unordered_map>
#include <utility>

namespace pico::detail
{

template <class Resource, class Reference> class AssetIdentityMap
{
public:
    void assign(const std::shared_ptr<Resource>& resource, Reference reference)
    {
        if (resource)
        {
            identities_.insert_or_assign(resource.get(), Identity{resource, std::move(reference)});
        }
    }

    [[nodiscard]] std::optional<Reference> find(const std::shared_ptr<Resource>& resource) const
    {
        const auto it = identities_.find(resource.get());
        if (it == identities_.end() || it->second.resource.expired())
        {
            return std::nullopt;
        }
        return it->second.reference;
    }

    void discard_expired()
    {
        std::erase_if(identities_, [](const auto& entry) { return entry.second.resource.expired(); });
    }

private:
    struct Identity
    {
        std::weak_ptr<Resource> resource;
        Reference reference;
    };

    std::unordered_map<const Resource*, Identity> identities_;
};

}
