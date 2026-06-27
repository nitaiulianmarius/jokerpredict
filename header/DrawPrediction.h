#pragma once

#include <vector>

namespace joker_predict
{
    struct DrawPrediction
    {
        std::vector<int> mainNumbers;
        std::vector<int> jokerNumbers;
    };
}
