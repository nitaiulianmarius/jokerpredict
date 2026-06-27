#include "PredictionEvaluator.h"

#include <algorithm>

namespace joker_predict
{
    PredictionEvaluation PredictionEvaluator::evaluate(const DrawPrediction& prediction, const Draw& realDraw) const
    {
        PredictionEvaluation evaluation;

        for (std::size_t index = 0; index < realDraw.size() - 1; ++index)
        {
            if (std::ranges::find(prediction.mainNumbers, realDraw[index]) != prediction.mainNumbers.end())
            {
                ++evaluation.matchedMainNumbers;
            }
        }

        evaluation.jokerFound = std::ranges::find(prediction.jokerNumbers, realDraw.back()) != prediction.jokerNumbers.end();
        return evaluation;
    }
}
