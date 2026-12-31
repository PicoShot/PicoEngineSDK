#pragma once

#include <cstdint>
#include <span>
#include <vector>

namespace pico
{
class Material;
}

namespace pico::detail
{

struct TextureUse;

class TextureUsers
{
public:
    void assign(Material& material, std::span<const std::uint32_t> slots);
    void release(Material& material);

    template <class Visit> void for_each_user(std::uint32_t slot, Visit&& visit) const
    {
        if (slot >= users_.size())
        {
            return;
        }
        for (const auto& user : users_[slot])
        {
            visit(*user.material);
        }
    }

private:
    struct User
    {
        Material* material = nullptr;
        std::uint32_t use = 0;
    };

    void add(Material& material, std::uint32_t use, std::uint32_t slot);
    void remove(const TextureUse& use);

    std::vector<std::vector<User>> users_;
};

}
