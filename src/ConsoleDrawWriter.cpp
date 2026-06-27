#include "ConsoleDrawWriter.h"

#include <ostream>

namespace joker_predict
{
    void ConsoleDrawWriter::write(const DrawList& draws, std::ostream& output) const
    {
        for (const Draw& draw : draws)
        {
            writeDraw(draw, output);
        }
    }

    void ConsoleDrawWriter::writeDraw(const Draw& draw, std::ostream& output)
    {
        for (std::size_t i = 0; i < draw.size(); ++i)
        {
                if (i > 0)
                {
                    output << ' ';
                }

            output << draw[i];
        }

        output << '\n';
    }
}
