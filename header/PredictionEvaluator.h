#pragma once

#include "DrawPrediction.h"
#include "PredictionEvaluation.h"
#include "Types.h"

namespace joker_predict
{
    class PredictionEvaluator
    {
    public:
        [[nodiscard]] PredictionEvaluation evaluate(const DrawPrediction& prediction, const Draw& realDraw) const;
    };
}
