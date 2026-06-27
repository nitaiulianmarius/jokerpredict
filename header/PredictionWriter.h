#pragma once

#include "BacktestSummary.h"
#include "DrawPrediction.h"
#include "PredictionEvaluation.h"
#include "Types.h"

#include <iosfwd>
#include <vector>

namespace joker_predict
{
    class PredictionWriter
    {
    public:
        void write(const DrawPrediction& prediction, std::ostream& output) const;
        void writePrediction(const DrawPrediction& prediction, std::ostream& output) const;
        void writeRealDraw(const Draw& draw, std::ostream& output) const;
        void writeEvaluation(const PredictionEvaluation& evaluation, std::ostream& output) const;
        void writeSummary(const BacktestSummary& summary, std::ostream& output) const;

    private:
        static void writeNumbers(const std::vector<int>& numbers, std::ostream& output);
    };
}
