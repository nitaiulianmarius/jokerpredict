#include "JokerArchiveApplication.h"

#include <string>
#include <utility>

namespace joker_predict
{
    JokerArchiveApplication::JokerArchiveApplication(
        const IHttpClient& httpClient,
        JokerDrawParser parser,
        ConsoleDrawWriter writer)
        : httpClient_(httpClient), parser_(std::move(parser)), writer_(std::move(writer))
    {
    }

    void JokerArchiveApplication::run(const wchar_t* archiveUrl, std::ostream& output) const
    {
        const DrawList draws = loadDraws(archiveUrl);
        writer_.write(draws, output);
    }

    void JokerArchiveApplication::run(
        const wchar_t* firstArchiveUrl,
        const wchar_t* secondArchiveUrl,
        std::ostream& output) const
    {
        DrawList draws = loadDraws(firstArchiveUrl);
        DrawList secondArchiveDraws = loadDraws(secondArchiveUrl);

        draws.insert(draws.end(), secondArchiveDraws.begin(), secondArchiveDraws.end());

        writer_.write(draws, output);
    }

    DrawList JokerArchiveApplication::loadDraws(const wchar_t* archiveUrl) const
    {
        const std::string html = httpClient_.get(archiveUrl);
        return parser_.parse(html);
    }
}
