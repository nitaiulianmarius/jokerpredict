#include "ParsedUrl.h"

#include <stdexcept>

namespace joker_predict
{
    ParsedUrl::ParsedUrl(const wchar_t* url)
    {
        URL_COMPONENTS parts{};
        parts.dwStructSize = sizeof(parts);
        parts.lpszHostName = host_;
        parts.dwHostNameLength = ARRAYSIZE(host_);
        parts.lpszUrlPath = path_;
        parts.dwUrlPathLength = ARRAYSIZE(path_);
        parts.dwSchemeLength = static_cast<DWORD>(-1);

        if (!WinHttpCrackUrl(url, 0, 0, &parts))
        {
            throw std::runtime_error("Could not parse the URL.");
        }

        port_ = parts.nPort;
        isHttps_ = parts.nScheme == INTERNET_SCHEME_HTTPS;
    }

    const wchar_t* ParsedUrl::host() const noexcept
    {
        return host_;
    }

    const wchar_t* ParsedUrl::path() const noexcept
    {
        return path_;
    }

    INTERNET_PORT ParsedUrl::port() const noexcept
    {
        return port_;
    }

    bool ParsedUrl::isHttps() const noexcept
    {
        return isHttps_;
    }
}
