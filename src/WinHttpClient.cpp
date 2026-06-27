#include "WinHttpClient.h"

#include <stdexcept>

namespace joker_predict
{
    std::string WinHttpClient::get(const wchar_t* url) const
    {
        const ParsedUrl parsedUrl(url);
        const WinHttpHandle session = openSession();
        const WinHttpHandle connection = connect(session, parsedUrl);
        const WinHttpHandle request = openRequest(connection, parsedUrl);

        configureRedirects(request);
        send(request);
        validateStatus(request);

        return readBody(request);
    }

    WinHttpHandle WinHttpClient::openSession()
    {
        WinHttpHandle session(WinHttpOpen(
            L"jokerPredict/1.0",
            WINHTTP_ACCESS_TYPE_DEFAULT_PROXY,
            WINHTTP_NO_PROXY_NAME,
            WINHTTP_NO_PROXY_BYPASS,
            0));

        if (!session.isValid())
        {
            throw std::runtime_error("Could not start the HTTP session.");
        }

        return session;
    }

    WinHttpHandle WinHttpClient::connect(const WinHttpHandle& session, const ParsedUrl& url)
    {
        WinHttpHandle connection(WinHttpConnect(session.get(), url.host(), url.port(), 0));
        if (!connection.isValid())
        {
            throw std::runtime_error("Could not connect to the server.");
        }

        return connection;
    }

    WinHttpHandle WinHttpClient::openRequest(const WinHttpHandle& connection, const ParsedUrl& url)
    {
        WinHttpHandle request(WinHttpOpenRequest(
            connection.get(),
            L"GET",
            url.path(),
            nullptr,
            WINHTTP_NO_REFERER,
            WINHTTP_DEFAULT_ACCEPT_TYPES,
            url.isHttps() ? WINHTTP_FLAG_SECURE : 0));

        if (!request.isValid())
        {
            throw std::runtime_error("Could not create the HTTP request.");
        }

        return request;
    }

    void WinHttpClient::configureRedirects(const WinHttpHandle& request)
    {
        DWORD redirectPolicy = WINHTTP_OPTION_REDIRECT_POLICY_ALWAYS;
        WinHttpSetOption(
            request.get(),
            WINHTTP_OPTION_REDIRECT_POLICY,
            &redirectPolicy,
            sizeof(redirectPolicy));
    }

    void WinHttpClient::send(const WinHttpHandle& request)
    {
        if (!WinHttpSendRequest(
                request.get(),
                WINHTTP_NO_ADDITIONAL_HEADERS,
                0,
                WINHTTP_NO_REQUEST_DATA,
                0,
                0,
                0) ||
            !WinHttpReceiveResponse(request.get(), nullptr))
        {
            throw std::runtime_error("The HTTP request failed.");
        }
    }

    void WinHttpClient::validateStatus(const WinHttpHandle& request)
    {
        DWORD statusCode = 0;
        DWORD statusCodeSize = sizeof(statusCode);
        if (!WinHttpQueryHeaders(
                request.get(),
                WINHTTP_QUERY_STATUS_CODE | WINHTTP_QUERY_FLAG_NUMBER,
                WINHTTP_HEADER_NAME_BY_INDEX,
                &statusCode,
                &statusCodeSize,
                WINHTTP_NO_HEADER_INDEX))
        {
            throw std::runtime_error("Could not read the HTTP status code.");
        }

        if (statusCode < 200 || statusCode >= 300)
        {
            throw std::runtime_error("The server returned an unexpected HTTP status code.");
        }
    }

    std::string WinHttpClient::readBody(const WinHttpHandle& request)
    {
        std::string body;
        DWORD available = 0;

        while (WinHttpQueryDataAvailable(request.get(), &available) && available > 0)
        {
            std::string chunk(available, '\0');
            DWORD read = 0;
            if (!WinHttpReadData(request.get(), chunk.data(), available, &read))
            {
                throw std::runtime_error("Could not read the HTTP response.");
            }

            chunk.resize(read);
            body += chunk;
        }

        return body;
    }
}
