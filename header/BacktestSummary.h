#pragma once

#include <cstddef>

namespace joker_predict
{
    struct BacktestSummary
    {
        std::size_t evaluatedDraws = 0;
        std::size_t totalMatchedMainNumbers = 0;
        std::size_t jokerFoundCount = 0;
        std::size_t completePredictionCount = 0;
        std::size_t lastCompletePredictionDrawNumber = 0;
    };
}
