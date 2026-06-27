#pragma once

#include "Types.h"

#include <string_view>

namespace joker_predict
{
    class InputDrawReader
    {
    public:
        [[nodiscard]] DrawList read(std::string_view filePath) const;
    };
}
