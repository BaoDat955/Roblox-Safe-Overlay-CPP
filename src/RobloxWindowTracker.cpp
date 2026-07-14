#include "RobloxWindowTracker.h"

#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>

#include <algorithm>
#include <cwctype>
#include <iterator>
#include <string>

namespace
{
    struct SearchContext
    {
        HWND hwnd = nullptr;
    };

    std::wstring ToLower(std::wstring text)
    {
        std::transform(
            text.begin(),
            text.end(),
            text.begin(),
            [](wchar_t character)
            {
                return static_cast<wchar_t>(
                    std::towlower(character));
            });

        return text;
    }

    bool IsRobloxWindow(HWND hwnd)
    {
        if (!IsWindowVisible(hwnd) || IsIconic(hwnd))
        {
            return false;
        }

        DWORD processId = 0;
        GetWindowThreadProcessId(hwnd, &processId);
        if (processId == 0)
        {
            return false;
        }

        HANDLE process = OpenProcess(
            PROCESS_QUERY_LIMITED_INFORMATION,
            FALSE,
            processId);

        if (process == nullptr)
        {
            return false;
        }

        wchar_t pathBuffer[1024]{};
        DWORD pathLength =
            static_cast<DWORD>(std::size(pathBuffer));

        const BOOL succeeded = QueryFullProcessImageNameW(
            process,
            0,
            pathBuffer,
            &pathLength);

        CloseHandle(process);

        if (!succeeded)
        {
            return false;
        }

        const std::wstring processPath = ToLower(
            std::wstring(pathBuffer, pathLength));

        return processPath.find(
            L"robloxplayerbeta.exe") != std::wstring::npos;
    }

    BOOL CALLBACK FindRobloxWindow(HWND hwnd, LPARAM parameter)
    {
        auto* context =
            reinterpret_cast<SearchContext*>(parameter);

        if (IsRobloxWindow(hwnd))
        {
            context->hwnd = hwnd;
            return FALSE;
        }

        return TRUE;
    }
}

bool RobloxWindowTracker::refresh()
{
    SearchContext context{};
    EnumWindows(
        FindRobloxWindow,
        reinterpret_cast<LPARAM>(&context));

    if (context.hwnd == nullptr)
    {
        area_ = {};
        return false;
    }

    RECT clientRectangle{};
    if (!GetClientRect(context.hwnd, &clientRectangle))
    {
        area_ = {};
        return false;
    }

    POINT topLeft{
        clientRectangle.left,
        clientRectangle.top
    };

    POINT bottomRight{
        clientRectangle.right,
        clientRectangle.bottom
    };

    if (!ClientToScreen(context.hwnd, &topLeft) ||
        !ClientToScreen(context.hwnd, &bottomRight))
    {
        area_ = {};
        return false;
    }

    area_.nativeHandle = context.hwnd;
    area_.x = topLeft.x;
    area_.y = topLeft.y;
    area_.width = bottomRight.x - topLeft.x;
    area_.height = bottomRight.y - topLeft.y;

    return area_.valid();
}
