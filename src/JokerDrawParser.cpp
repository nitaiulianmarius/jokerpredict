#include "JokerDrawParser.h"

#include "Constants.h"

#include <algorithm>
#include <regex>

namespace joker_predict
{
    DrawList JokerDrawParser::parse(std::string_view html) const
    {
        DrawList draws;

        for (const std::string& row : tableReader_.rows(html))
        {
            const std::vector<std::string> cells = tableReader_.cells(row);
            if (cells.size() <= LastJokerCell)
            {
                continue;
            }

            if (!isArchiveDrawRow(cells))
            {
                continue;
            }

            Draw draw = extractDraw(cells);
            if (draw.size() == ExpectedDrawSize)
            {
                draws.push_back(draw);
            }
        }

        std::ranges::reverse(draws);
        return draws;
    }

    bool JokerDrawParser::isArchiveDrawRow(const std::vector<std::string>& cells)
    {
        const std::regex archiveDatePattern(R"(^\s*(Jo|Du),\s+.*\d{4}\s*$)");
        return !cells.empty() && std::regex_search(cells.front(), archiveDatePattern);
    }

    Draw JokerDrawParser::extractDraw(const std::vector<std::string>& cells)
    {
        Draw draw;

        for (std::size_t cellIndex = FirstNumberCell; cellIndex <= LastJokerCell; ++cellIndex)
        {
            const std::vector<int> numbers = extractIntegers(cells[cellIndex]);
            if (numbers.size() != 1)
            {
                return {};
            }

            draw.push_back(numbers.front());
        }

        return draw;
    }

    std::vector<int> JokerDrawParser::extractIntegers(const std::string& text)
    {
        std::vector<int> values;
        const std::regex numberPattern(R"(\d+)");

        for (std::sregex_iterator it(text.begin(), text.end(), numberPattern), end; it != end; ++it)
        {
            values.push_back(std::stoi(it->str()));
        }

        return values;
    }
}
