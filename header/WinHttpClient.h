#pragma once

#include "IHttpClient.h"
#include "ParsedUrl.h"
#include "WinHttpHandle.h"

#include <string>

namespace joker_predict
{
    class WinHttpClient final : public IHttpClient
    {
    public:
        [[nodiscard]] std::string get(const wchar_t* url) const override;

    private:
        [[nodiscard]] static WinHttpHandle openSession();
        [[nodiscard]] static WinHttpHandle connect(const WinHttpHandle& session, const ParsedUrl& url);
        [[nodiscard]] static WinHttpHandle openRequest(const WinHttpHandle& connection, const ParsedUrl& url);

        static void configureRedirects(const WinHttpHandle& request);
        static void send(const WinHttpHandle& request);
        static void validateStatus(const WinHttpHandle& request);

        [[nodiscard]] static std::string readBody(const WinHttpHandle& request);
    };
}
