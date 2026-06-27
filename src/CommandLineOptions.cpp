#include "CommandLineOptions.h"

#include <stdexcept>
#include <string_view>

namespace joker_predict
{
    ApplicationOptions CommandLineOptions::parse(int argumentCount, char* arguments[])
    {
        constexpr std::string_view SourcePrefix = "--source=";
        constexpr std::string_view PredictionPrefix = "--prediction=";
        constexpr std::string_view ProfilePrefix = "--profile=";
        ApplicationOptions options;

        for (int index = 1; index < argumentCount; ++index)
        {
            const std::string_view argument(arguments[index]);
            if (argument.starts_with(SourcePrefix))
            {
                const std::string_view value = argument.substr(SourcePrefix.size());
                if (value == "local")
                {
                    options.sourceMode = SourceMode::Local;
                }
                else if (value == "remote")
                {
                    options.sourceMode = SourceMode::Remote;
                }
                else
                {
                    throw std::runtime_error("Invalid source. Use --source=local or --source=remote.");
                }

                continue;
            }

            if (argument.starts_with(PredictionPrefix) || argument.starts_with(ProfilePrefix))
            {
                const std::string_view value = argument.starts_with(PredictionPrefix)
                    ? argument.substr(PredictionPrefix.size())
                    : argument.substr(ProfilePrefix.size());
                if (value == "medium")
                {
                    options.predictionProfile = PredictionProfile::Medium;
                }
                else if (value == "high")
                {
                    options.predictionProfile = PredictionProfile::High;
                }
                else
                {
                    throw std::runtime_error("Invalid prediction profile. Use --profile=medium or --profile=high.");
                }

                continue;
            }

            throw std::runtime_error(
                "Unknown argument. Use --source=local|remote and --profile=medium|high.");
        }

        return options;
    }
}
