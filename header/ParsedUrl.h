#pragma once

#include <windows.h>
#include <winhttp.h>

namespace joker_predict
{
    class ParsedUrl
    {
    public:
        explicit ParsedUrl(const wchar_t* url);

        [[nodiscard]] const wchar_t* host() const noexcept;
        [[nodiscard]] const wchar_t* path() const noexcept;
        [[nodiscard]] INTERNET_PORT port() const noexcept;
        [[nodiscard]] bool isHttps() const noexcept;

    private:
        wchar_t host_[256]{};
        wchar_t path_[2048]{};
        INTERNET_PORT port_ = INTERNET_DEFAULT_HTTP_PORT;
        bool isHttps_ = false;
    };
}
