#pragma once

#include "DrawPrediction.h"
#include "PredictionProfile.h"
#include "Types.h"

namespace joker_predict
{
    class DrawStatisticsPredictor
    {
    public:
        explicit DrawStatisticsPredictor(PredictionProfile profile = PredictionProfile::Medium);

        [[nodiscard]] DrawPrediction predict(const DrawList& draws) const;

    private:
        PredictionProfile profile_ = PredictionProfile::Medium;
    };
}
