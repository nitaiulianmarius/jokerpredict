#pragma once

#include "ApplicationOptions.h"

namespace joker_predict
{
    class CommandLineOptions
    {
    public:
        [[nodiscard]] static ApplicationOptions parse(int argumentCount, char* arguments[]);
    };
}
