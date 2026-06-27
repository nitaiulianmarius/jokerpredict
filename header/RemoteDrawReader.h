#pragma once

#include "IHttpClient.h"
#include "JokerDrawParser.h"
#include "Types.h"

namespace joker_predict
{
    class RemoteDrawReader
    {
    public:
        RemoteDrawReader(const IHttpClient& httpClient, JokerDrawParser parser);

        [[nodiscard]] DrawList read(const wchar_t* firstArchiveUrl, const wchar_t* secondArchiveUrl) const;

    private:
        [[nodiscard]] DrawList readSingleArchive(const wchar_t* archiveUrl) const;

        const IHttpClient& httpClient_;
        JokerDrawParser parser_;
    };
}
