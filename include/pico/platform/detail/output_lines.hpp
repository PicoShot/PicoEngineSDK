#pragma once

#include <functional>
#include <string>
#include <string_view>

namespace pico::detail
{

class OutputLines
{
public:
    explicit OutputLines(const std::function<void(std::string_view)>& on_line) : on_line_(on_line) {}

    void add(std::string_view text)
    {
        for (auto end = text.find('\n'); end != std::string_view::npos; end = text.find('\n'))
        {
            unfinished_ += text.substr(0, end);
            finish();
            text.remove_prefix(end + 1);
        }
        unfinished_ += text;
    }

    void finish_last()
    {
        if (!unfinished_.empty())
        {
            finish();
        }
    }

private:
    void finish()
    {
        if (unfinished_.ends_with('\r'))
        {
            unfinished_.pop_back();
        }
        if (on_line_)
        {
            on_line_(unfinished_);
        }
        unfinished_.clear();
    }

    const std::function<void(std::string_view)>& on_line_;
    std::string unfinished_;
};

}
