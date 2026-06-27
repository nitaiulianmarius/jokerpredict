#pragma once

#include <regex>
#include <string>
#include <string_view>
#include <vector>

namespace joker_predict
{
    class HtmlTableReader
    {
    public:
        [[nodiscard]] std::vector<std::string> rows(std::string_view html) const;
        [[nodiscard]] std::vector<std::string> cells(std::string_view rowHtml) const;

    private:
        [[nodiscard]] static std::vector<std::string> matchGroup(std::string_view text, const std::regex& pattern);
        [[nodiscard]] static std::string stripTags(std::string text);

        const std::regex rowPattern_{R"(<tr[^>]*>([\s\S]*?)</tr>)", std::regex::icase};
        const std::regex cellPattern_{R"(<t[dh][^>]*>([\s\S]*?)</t[dh]>)", std::regex::icase};
    };
}
