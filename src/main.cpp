#include "BacktestRunner.h"
#include "ApplicationOptions.h"
#include "CommandLineOptions.h"
#include "Constants.h"
#include "DrawArchiveWriter.h"
#include "InputDrawReader.h"
#include "JokerArchiveApplication.h"
#include "JokerDrawParser.h"
#include "RemoteDrawReader.h"
#include "SourceMode.h"
#include "WinHttpClient.h"

#include <exception>
#include <iostream>

namespace
{
    [[nodiscard]] joker_predict::DrawList loadArchive(joker_predict::SourceMode sourceMode)
    {
        if (sourceMode == joker_predict::SourceMode::Remote)
        {
            const joker_predict::WinHttpClient httpClient;
            const joker_predict::RemoteDrawReader remoteReader(
                httpClient,
                joker_predict::JokerDrawParser{});
            const joker_predict::DrawArchiveWriter archiveWriter;

            joker_predict::DrawList archive = remoteReader.read(
                joker_predict::PreviousArchiveUrl,
                joker_predict::ArchiveUrl);
            archiveWriter.write(joker_predict::InputFilePath, archive);

            return archive;
        }

        const joker_predict::InputDrawReader reader;
        return reader.read(joker_predict::InputFilePath);
    }
}

int main(int argc, char* argv[])
{
    try
    {
        const joker_predict::ApplicationOptions options =
            joker_predict::CommandLineOptions::parse(argc, argv);
        const joker_predict::BacktestRunner runner(
            joker_predict::DrawStatisticsPredictor{ options.predictionProfile },
            joker_predict::PredictionEvaluator{},
            joker_predict::PredictionWriter{});

        const joker_predict::DrawList archive = loadArchive(options.sourceMode);
        runner.run(archive, std::cout);
    }
    catch (const std::exception& ex)
    {
        std::cerr << "Error: " << ex.what() << '\n';
        return 1;
    }

    return 0;
}
