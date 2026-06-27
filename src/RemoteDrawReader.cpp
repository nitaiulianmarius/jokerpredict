#include "RemoteDrawReader.h"

#include <string>
#include <utility>

namespace joker_predict
{
    RemoteDrawReader::RemoteDrawReader(const IHttpClient& httpClient, JokerDrawParser parser)
        : httpClient_(httpClient), parser_(std::move(parser))
    {
    }

    DrawList RemoteDrawReader::read(const wchar_t* firstArchiveUrl, const wchar_t* secondArchiveUrl) const
    {
        DrawList draws = readSingleArchive(firstArchiveUrl);
        DrawList secondArchiveDraws = readSingleArchive(secondArchiveUrl);

        draws.insert(draws.end(), secondArchiveDraws.begin(), secondArchiveDraws.end());
        return draws;
    }

    DrawList RemoteDrawReader::readSingleArchive(const wchar_t* archiveUrl) const
    {
        const std::string html = httpClient_.get(archiveUrl);
        return parser_.parse(html);
    }
}
