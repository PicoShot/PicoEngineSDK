#pragma once

#include <pico/core/api.hpp>
#include <pico/gui/layout.hpp>

#include <span>

namespace pico::gui
{

struct PageLink
{
    const char* title = "";
    const char* icon = nullptr;
};

namespace detail
{
inline constexpr Length PAGE_LIST_WIDTH{170};

[[nodiscard]] PICO_API bool pages_fit_beside_list();
PICO_API void page_list(int& selected, std::span<const PageLink> links);
PICO_API void page_selector(int& selected, std::span<const PageLink> links);
}

inline void pages(const char* name, int& selected, std::span<const PageLink> links, auto&& body)
{
    scope(hash_id(name),
          [&]
          {
              if (!detail::pages_fit_beside_list())
              {
                  detail::page_selector(selected, links);
                  body();
                  return;
              }
              row(
                  [&]
                  {
                      column({.width = detail::PAGE_LIST_WIDTH, .height = fill, .id = hash_id("PageList")},
                             [&] { detail::page_list(selected, links); });
                      column({.width = fill, .height = fill, .id = hash_id("Page")}, body);
                  });
          });
}

}
