#pragma once

#include <string>

namespace joker_predict
{
    class IHttpClient
    {
    public:
        virtual ~IHttpClient() = default;

        [[nodiscard]] virtual std::string get(const wchar_t* url) const = 0;
    };
}
