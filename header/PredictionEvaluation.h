#pragma once

#include <cstddef>

namespace joker_predict
{
    struct PredictionEvaluation
    {
        std::size_t matchedMainNumbers = 0;
        bool jokerFound = false;
    };
}
