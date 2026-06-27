#include "BacktestRunner.h"

#include <ostream>
#include <utility>

namespace joker_predict
{
    BacktestRunner::BacktestRunner(
        DrawStatisticsPredictor predictor,
        PredictionEvaluator evaluator,
        PredictionWriter writer)
        : predictor_(std::move(predictor)), evaluator_(std::move(evaluator)), writer_(std::move(writer))
    {
    }

    void BacktestRunner::run(const DrawList& archive, std::ostream& output) const
    {
        DrawList knownHistory;
        BacktestSummary summary;

        for (const Draw& realDraw : archive)
        {
            const DrawPrediction prediction = predictor_.predict(knownHistory);
            const PredictionEvaluation evaluation = evaluator_.evaluate(prediction, realDraw);

            ++summary.evaluatedDraws;
            summary.totalMatchedMainNumbers += evaluation.matchedMainNumbers;
            if (evaluation.jokerFound)
            {
                ++summary.jokerFoundCount;
            }
            if (evaluation.matchedMainNumbers == 5 && evaluation.jokerFound)
            {
                ++summary.completePredictionCount;
                summary.lastCompletePredictionDrawNumber = summary.evaluatedDraws;
            }

            writer_.writePrediction(prediction, output);
            writer_.writeRealDraw(realDraw, output);
            writer_.writeEvaluation(evaluation, output);
            output << '\n';

            knownHistory.push_back(realDraw);
        }

        writer_.writeSummary(summary, output);

        const DrawPrediction finalPrediction = predictor_.predict(knownHistory);
        writer_.writePrediction(finalPrediction, output);
    }
}
