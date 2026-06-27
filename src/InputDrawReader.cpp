#include "InputDrawReader.h"

#include "Constants.h"

#include <fstream>
#include <sstream>
#include <stdexcept>

namespace joker_predict
{
    DrawList InputDrawReader::read(std::string_view filePath) const
    {
        std::ifstream input{ std::string(filePath) };
        if (!input)
        {
            throw std::runtime_error("Could not open input.txt.");
        }

        DrawList draws;
        std::string line;
        std::size_t lineNumber = 0;

        while (std::getline(input, line))
        {
            ++lineNumber;
            if (line.empty())
            {
                continue;
            }

            std::istringstream lineStream(line);
            Draw draw;
            int value = 0;

            while (lineStream >> value)
            {
                draw.push_back(value);
            }

            if (draw.size() != ExpectedDrawSize)
            {
                throw std::runtime_error("Invalid line in input.txt.");
            }

            for (std::size_t index = 0; index < draw.size(); ++index)
            {
                const bool isJoker = index == draw.size() - 1;
                const int minValue = isJoker ? JokerNumberMin : MainNumberMin;
                const int maxValue = isJoker ? JokerNumberMax : MainNumberMax;

                if (draw[index] < minValue || draw[index] > maxValue)
                {
                    throw std::runtime_error("Number outside the accepted range in input.txt.");
                }
            }

            draws.push_back(draw);
        }

        if (draws.empty())
        {
            throw std::runtime_error("input.txt does not contain draws.");
        }

        return draws;
    }
}
