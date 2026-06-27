#include "DrawArchiveWriter.h"

#include <fstream>
#include <stdexcept>
#include <string>

namespace joker_predict
{
    void DrawArchiveWriter::write(std::string_view filePath, const DrawList& draws) const
    {
        std::ofstream output{ std::string(filePath), std::ios::trunc };
        if (!output)
        {
            throw std::runtime_error("Could not overwrite input.txt.");
        }

        for (const Draw& draw : draws)
        {
            for (std::size_t index = 0; index < draw.size(); ++index)
            {
                if (index > 0)
                {
                    output << ' ';
                }

                output << draw[index];
            }

            output << '\n';
        }
    }
}
