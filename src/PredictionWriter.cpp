#include "PredictionWriter.h"

#include "Constants.h"

#include <iomanip>
#include <ostream>
#include <sstream>

namespace joker_predict
{
    void PredictionWriter::write(const DrawPrediction& prediction, std::ostream& output) const
    {
        writePrediction(prediction, output);
    }

    void PredictionWriter::writePrediction(const DrawPrediction& prediction, std::ostream& output) const
    {
        output << "Selected numbers (" << prediction.mainNumbers.size() << "): ";
        writeNumbers(prediction.mainNumbers, output);
        output << '\n';

        output << "Joker: ";
        writeNumbers(prediction.jokerNumbers, output);
        output << '\n';
    }

    void PredictionWriter::writeRealDraw(const Draw& draw, std::ostream& output) const
    {
        output << "Actual draw: ";
        writeNumbers(draw, output);
        output << '\n';
    }

    void PredictionWriter::writeEvaluation(const PredictionEvaluation& evaluation, std::ostream& output) const
    {
        const std::size_t percent = evaluation.matchedMainNumbers * 100 / 5;

        output << "Hit rate: "
            << evaluation.matchedMainNumbers << "/5 = "
            << percent << "%, "
            << (evaluation.jokerFound ? "joker found" : "joker not found")
            << '\n';
    }

    void PredictionWriter::writeSummary(const BacktestSummary& summary, std::ostream& output) const
    {
        const std::size_t totalPossibleMainHits = summary.evaluatedDraws * 5;
        const double averageMainHits = summary.evaluatedDraws == 0
            ? 0.0
            : static_cast<double>(summary.totalMatchedMainNumbers) / static_cast<double>(summary.evaluatedDraws);
        const double mainHitPercent = totalPossibleMainHits == 0
            ? 0.0
            : static_cast<double>(summary.totalMatchedMainNumbers) * 100.0 / static_cast<double>(totalPossibleMainHits);
        const double jokerPercent = summary.evaluatedDraws == 0
            ? 0.0
            : static_cast<double>(summary.jokerFoundCount) * 100.0 / static_cast<double>(summary.evaluatedDraws);
        const double completePredictionRate = summary.completePredictionCount == 0
            ? 0.0
            : static_cast<double>(summary.evaluatedDraws) / static_cast<double>(summary.completePredictionCount);

        output << "Backtest summary: "
            << averageMainHits << "/5 average, "
            << mainHitPercent << "% main numbers, "
            << jokerPercent << "% joker found"
            << '\n';

        output << "5/5+joker: ";
        if (summary.completePredictionCount == 0)
        {
            output << "0/-, last complete prediction: never";
        }
        else
        {
            std::ostringstream rateText;
            rateText << std::fixed << std::setprecision(1) << completePredictionRate;

            output << "1/" << rateText.str()
                << ", last complete prediction: "
                << (summary.evaluatedDraws - summary.lastCompletePredictionDrawNumber)
                << " draws ago";
        }

        output << '\n';
    }

    void PredictionWriter::writeNumbers(const std::vector<int>& numbers, std::ostream& output)
    {
        for (std::size_t index = 0; index < numbers.size(); ++index)
        {
            if (index > 0)
            {
                output << ' ';
            }

            output << numbers[index];
        }
    }
}
