#pragma once

#include <array>
#include <cstddef>

namespace joker_predict
{
    inline constexpr wchar_t PreviousArchiveUrl[] = L"http://noroc-chior.ro/Loto/joker/arhiva-rezultate.php?Y=2025";
    inline constexpr wchar_t ArchiveUrl[] = L"http://noroc-chior.ro/Loto/joker/arhiva-rezultate.php";
    inline constexpr char InputFilePath[] = "input.txt";
    inline constexpr std::size_t FirstNumberCell = 1;
    inline constexpr std::size_t LastJokerCell = 6;
    inline constexpr std::size_t ExpectedDrawSize = 6;
    inline constexpr int MainNumberMin = 1;
    inline constexpr int MainNumberMax = 45;
    inline constexpr int JokerNumberMin = 1;
    inline constexpr int JokerNumberMax = 20;
    inline constexpr std::array<std::size_t, 27> MediumMainPredictionRanks{
        4, 5, 8, 11, 12, 13, 14, 15, 17,
        18, 20, 21, 22, 23, 27, 28, 30, 31,
        32, 33, 35, 36, 37, 38, 41, 44, 45
    };
    inline constexpr std::array<std::size_t, 37> HighMainPredictionRanks{
        1, 2, 3, 4, 5, 6, 7, 8, 9, 10,
        13, 14, 15, 16, 17, 18, 19, 20, 21,
        23, 24, 25, 26, 28, 30, 31, 32, 33,
        34, 35, 36, 39, 41, 42, 43, 44, 45
    };
    inline constexpr std::array<std::size_t, 10> MediumJokerPredictionRanks{
        1, 3, 4, 5, 6, 8, 13, 14, 15, 17
    };
    inline constexpr std::array<std::size_t, 15> HighJokerPredictionRanks{
        1, 2, 3, 4, 6, 7, 8, 11, 13, 14, 15, 16, 17, 19, 20
    };
    inline constexpr std::size_t MainShortPredictionWindow = 5;
    inline constexpr std::size_t MainLongPredictionWindow = 40;
    inline constexpr double MainLongFrequencyPenalty = 2.0;
    inline constexpr std::size_t HighPredictionWindow = 10;
    inline constexpr std::size_t JokerPredictionWindow = 10;
    inline constexpr double JokerRecentFrequencyWeight = 0.5;
    inline constexpr double JokerDueScoreWeight = -0.5;
}
