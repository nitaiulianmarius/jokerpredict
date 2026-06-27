#pragma once

#include "Types.h"

#include <iosfwd>

namespace joker_predict
{
    class ConsoleDrawWriter
    {
    public:
        void write(const DrawList& draws, std::ostream& output) const;

    private:
        static void writeDraw(const Draw& draw, std::ostream& output);
    };
}
