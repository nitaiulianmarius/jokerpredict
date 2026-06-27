#pragma once

#include "PredictionProfile.h"
#include "SourceMode.h"

namespace joker_predict
{
    struct ApplicationOptions
    {
        SourceMode sourceMode = SourceMode::Local;
        PredictionProfile predictionProfile = PredictionProfile::Medium;
    };
}
