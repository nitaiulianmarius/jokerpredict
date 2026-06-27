#include "DrawStatisticsPredictor.h"

#include "Constants.h"

#include <algorithm>
#include <array>
#include <limits>
#include <vector>

namespace joker_predict
{
    namespace
    {
        struct NumberScore
        {
            int number = 0;
            double score = 0.0;
        };

        template <std::size_t RangeSize>
        [[nodiscard]] std::vector<NumberScore> buildScores(
            const std::array<double, RangeSize>& scoresByNumber,
            int minNumber)
        {
            std::vector<NumberScore> scores;
            scores.reserve(RangeSize - 1);

            for (std::size_t number = minNumber; number < RangeSize; ++number)
            {
                scores.push_back(NumberScore{
                    static_cast<int>(number),
                    scoresByNumber[number]
                });
            }

            std::ranges::sort(scores, [](const NumberScore& left, const NumberScore& right) {
                if (left.score == right.score)
                {
                    return left.number < right.number;
                }

                return left.score > right.score;
            });

            return scores;
        }

        template <std::size_t RangeSize>
        [[nodiscard]] std::array<double, RangeSize> normalizeScores(const std::array<double, RangeSize>& scores)
        {
            double minScore = std::numeric_limits<double>::max();
            double maxScore = std::numeric_limits<double>::lowest();

            for (std::size_t number = 1; number < RangeSize; ++number)
            {
                minScore = std::min(minScore, scores[number]);
                maxScore = std::max(maxScore, scores[number]);
            }

            std::array<double, RangeSize> normalized{};
            if (minScore == maxScore)
            {
                return normalized;
            }

            for (std::size_t number = 1; number < RangeSize; ++number)
            {
                normalized[number] = (scores[number] - minScore) / (maxScore - minScore);
            }

            return normalized;
        }

        template <std::size_t RankCount>
        void appendRankedNumbers(
            const std::vector<NumberScore>& scores,
            const std::array<std::size_t, RankCount>& ranks,
            std::vector<int>& destination)
        {
            destination.reserve(ranks.size());

            for (const std::size_t rank : ranks)
            {
                const std::size_t index = rank - 1;
                if (index < scores.size())
                {
                    destination.push_back(scores[index].number);
                }
            }

            std::ranges::sort(destination);
        }
    }

    DrawStatisticsPredictor::DrawStatisticsPredictor(PredictionProfile profile)
        : profile_(profile)
    {
    }

    DrawPrediction DrawStatisticsPredictor::predict(const DrawList& draws) const
    {
        std::array<double, MainNumberMax + 1> mainShortFrequencies{};
        std::array<double, MainNumberMax + 1> mainLongFrequencies{};
        std::array<double, MainNumberMax + 1> highMainRecentFrequencies{};
        std::array<double, MainNumberMax + 1> mainTotalFrequencies{};
        std::array<double, MainNumberMax + 1> mainAges{};
        mainAges.fill(static_cast<double>(draws.size()));

        std::array<double, JokerNumberMax + 1> jokerRecentFrequencies{};
        std::array<double, JokerNumberMax + 1> jokerTotalFrequencies{};
        std::array<double, JokerNumberMax + 1> jokerAges{};
        jokerAges.fill(static_cast<double>(draws.size()));

        for (std::size_t drawIndex = 0; drawIndex < draws.size(); ++drawIndex)
        {
            const Draw& draw = draws[drawIndex];
            const std::size_t age = draws.size() - 1 - drawIndex;

            for (std::size_t index = 0; index < draw.size() - 1; ++index)
            {
                const int number = draw[index];
                ++mainTotalFrequencies[number];
                mainAges[number] = static_cast<double>(age);
            }

            if (age < MainShortPredictionWindow)
            {
                for (std::size_t index = 0; index < draw.size() - 1; ++index)
                {
                    ++mainShortFrequencies[draw[index]];
                }
            }

            if (age < MainLongPredictionWindow)
            {
                for (std::size_t index = 0; index < draw.size() - 1; ++index)
                {
                    ++mainLongFrequencies[draw[index]];
                }
            }

            if (age < HighPredictionWindow)
            {
                for (std::size_t index = 0; index < draw.size() - 1; ++index)
                {
                    ++highMainRecentFrequencies[draw[index]];
                }
            }

            const int jokerNumber = draw.back();
            ++jokerTotalFrequencies[jokerNumber];
            jokerAges[jokerNumber] = static_cast<double>(age);

            if (age < JokerPredictionWindow)
            {
                ++jokerRecentFrequencies[jokerNumber];
            }
        }

        std::array<double, MainNumberMax + 1> mediumMainCombinedScores{};
        for (std::size_t number = MainNumberMin; number <= MainNumberMax; ++number)
        {
            const double normalizedLongFrequency =
                mainLongFrequencies[number] *
                static_cast<double>(MainShortPredictionWindow) /
                static_cast<double>(MainLongPredictionWindow);
            mediumMainCombinedScores[number] =
                mainShortFrequencies[number] -
                MainLongFrequencyPenalty * normalizedLongFrequency;
        }

        std::array<double, MainNumberMax + 1> mainDueScores{};
        for (std::size_t number = MainNumberMin; number <= MainNumberMax; ++number)
        {
            const double expectedGap = static_cast<double>(draws.size() + 1) / (mainTotalFrequencies[number] + 1.0);
            mainDueScores[number] = expectedGap == 0.0 ? 0.0 : mainAges[number] / expectedGap;
        }

        const std::array<double, MainNumberMax + 1> normalizedHighMainRecentFrequencies =
            normalizeScores(highMainRecentFrequencies);
        const std::array<double, MainNumberMax + 1> normalizedMainDueScores =
            normalizeScores(mainDueScores);

        std::array<double, MainNumberMax + 1> highMainCombinedScores{};
        for (std::size_t number = MainNumberMin; number <= MainNumberMax; ++number)
        {
            highMainCombinedScores[number] =
                0.5 * normalizedHighMainRecentFrequencies[number] +
                0.5 * normalizedMainDueScores[number];
        }

        std::array<double, JokerNumberMax + 1> jokerDueScores{};
        for (std::size_t number = JokerNumberMin; number <= JokerNumberMax; ++number)
        {
            const double expectedGap = static_cast<double>(draws.size() + 1) / (jokerTotalFrequencies[number] + 1.0);
            jokerDueScores[number] = expectedGap == 0.0 ? 0.0 : jokerAges[number] / expectedGap;
        }

        const std::array<double, JokerNumberMax + 1> normalizedJokerRecentFrequencies =
            normalizeScores(jokerRecentFrequencies);
        const std::array<double, JokerNumberMax + 1> normalizedJokerDueScores =
            normalizeScores(jokerDueScores);

        std::array<double, JokerNumberMax + 1> jokerCombinedScores{};
        for (std::size_t number = JokerNumberMin; number <= JokerNumberMax; ++number)
        {
            jokerCombinedScores[number] =
                JokerRecentFrequencyWeight * normalizedJokerRecentFrequencies[number] +
                JokerDueScoreWeight * normalizedJokerDueScores[number];
        }

        const bool isHighProfile = profile_ == PredictionProfile::High;

        std::vector<NumberScore> mainScores = buildScores(
            isHighProfile ? highMainCombinedScores : mediumMainCombinedScores,
            MainNumberMin);

        std::vector<NumberScore> jokerScores = buildScores(
            isHighProfile ? jokerRecentFrequencies : jokerCombinedScores,
            JokerNumberMin);

        DrawPrediction prediction;

        if (isHighProfile)
        {
            appendRankedNumbers(mainScores, HighMainPredictionRanks, prediction.mainNumbers);
            appendRankedNumbers(jokerScores, HighJokerPredictionRanks, prediction.jokerNumbers);
        }
        else
        {
            appendRankedNumbers(mainScores, MediumMainPredictionRanks, prediction.mainNumbers);
            appendRankedNumbers(jokerScores, MediumJokerPredictionRanks, prediction.jokerNumbers);
        }

        return prediction;
    }
}
