#pragma once

#include "ConsoleDrawWriter.h"
#include "IHttpClient.h"
#include "JokerDrawParser.h"

#include <iosfwd>

namespace joker_predict
{
    class JokerArchiveApplication
    {
    public:
        JokerArchiveApplication(const IHttpClient& httpClient, JokerDrawParser parser, ConsoleDrawWriter writer);

        void run(const wchar_t* archiveUrl, std::ostream& output) const;
        void run(const wchar_t* firstArchiveUrl, const wchar_t* secondArchiveUrl, std::ostream& output) const;

    private:
        [[nodiscard]] DrawList loadDraws(const wchar_t* archiveUrl) const;

        const IHttpClient& httpClient_;
        JokerDrawParser parser_;
        ConsoleDrawWriter writer_;
    };
}
