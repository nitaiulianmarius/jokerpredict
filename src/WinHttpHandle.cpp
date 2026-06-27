#include "WinHttpHandle.h"

namespace joker_predict
{
    WinHttpHandle::WinHttpHandle(HINTERNET handle) noexcept : handle_(handle)
    {
    }

    WinHttpHandle::~WinHttpHandle()
    {
        reset();
    }

    WinHttpHandle::WinHttpHandle(WinHttpHandle&& other) noexcept : handle_(other.release())
    {
    }

    WinHttpHandle& WinHttpHandle::operator=(WinHttpHandle&& other) noexcept
    {
        if (this != &other)
        {
            reset(other.release());
        }

        return *this;
    }

    HINTERNET WinHttpHandle::get() const noexcept
    {
        return handle_;
    }

    bool WinHttpHandle::isValid() const noexcept
    {
        return handle_ != nullptr;
    }

    HINTERNET WinHttpHandle::release() noexcept
    {
        HINTERNET handle = handle_;
        handle_ = nullptr;
        return handle;
    }

    void WinHttpHandle::reset(HINTERNET handle) noexcept
    {
        if (handle_ != nullptr)
        {
            WinHttpCloseHandle(handle_);
        }

        handle_ = handle;
    }
}
