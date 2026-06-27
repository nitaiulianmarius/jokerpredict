#pragma once

#include "HtmlTableReader.h"
#include "Types.h"

#include <string>
#include <string_view>
#include <vector>

namespace joker_predict
{
    class JokerDrawParser
    {
    public:
        [[nodiscard]] DrawList parse(std::string_view html) const;

    private:
        [[nodiscard]] static bool isArchiveDrawRow(const std::vector<std::string>& cells);
        [[nodiscard]] static Draw extractDraw(const std::vector<std::string>& cells);
        [[nodiscard]] static std::vector<int> extractIntegers(const std::string& text);

        HtmlTableReader tableReader_;
    };
}
