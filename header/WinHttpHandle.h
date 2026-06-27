#pragma once

#include <windows.h>
#include <winhttp.h>

namespace joker_predict
{
    class WinHttpHandle
    {
    public:
        explicit WinHttpHandle(HINTERNET handle = nullptr) noexcept;
        ~WinHttpHandle();

        WinHttpHandle(const WinHttpHandle&) = delete;
        WinHttpHandle& operator=(const WinHttpHandle&) = delete;

        WinHttpHandle(WinHttpHandle&& other) noexcept;
        WinHttpHandle& operator=(WinHttpHandle&& other) noexcept;

        [[nodiscard]] HINTERNET get() const noexcept;
        [[nodiscard]] bool isValid() const noexcept;
        [[nodiscard]] HINTERNET release() noexcept;

        void reset(HINTERNET handle = nullptr) noexcept;

    private:
        HINTERNET handle_ = nullptr;
    };
}
