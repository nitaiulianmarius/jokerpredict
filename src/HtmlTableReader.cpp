#include "HtmlTableReader.h"

namespace joker_predict
{
    std::vector<std::string> HtmlTableReader::rows(std::string_view html) const
    {
        return matchGroup(html, rowPattern_);
    }

    std::vector<std::string> HtmlTableReader::cells(std::string_view rowHtml) const
    {
        std::vector<std::string> result;

        for (std::string cell : matchGroup(rowHtml, cellPattern_))
        {
            result.push_back(stripTags(cell));
        }

        return result;
    }

    std::vector<std::string> HtmlTableReader::matchGroup(std::string_view text, const std::regex& pattern)
    {
        const std::string source(text);
        std::vector<std::string> matches;

        for (std::sregex_iterator it(source.begin(), source.end(), pattern), end; it != end; ++it)
        {
            matches.push_back((*it)[1].str());
        }

        return matches;
    }

    std::string HtmlTableReader::stripTags(std::string text)
    {
        text = std::regex_replace(text, std::regex("<[^>]*>"), " ");
        text = std::regex_replace(text, std::regex("&nbsp;|&#160;"), " ");
        return text;
    }
}
