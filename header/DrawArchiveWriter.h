#pragma once

#include "Types.h"

#include <string_view>

namespace joker_predict
{
    class DrawArchiveWriter
    {
    public:
        void write(std::string_view filePath, const DrawList& draws) const;
    };
}
