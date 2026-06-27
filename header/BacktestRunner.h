#pragma once

#include "DrawStatisticsPredictor.h"
#include "PredictionEvaluator.h"
#include "PredictionWriter.h"
#include "Types.h"

#include <iosfwd>

namespace joker_predict
{
    class BacktestRunner
    {
    public:
        BacktestRunner(
            DrawStatisticsPredictor predictor,
            PredictionEvaluator evaluator,
            PredictionWriter writer);

        void run(const DrawList& archive, std::ostream& output) const;

    private:
        DrawStatisticsPredictor predictor_;
        PredictionEvaluator evaluator_;
        PredictionWriter writer_;
    };
}
