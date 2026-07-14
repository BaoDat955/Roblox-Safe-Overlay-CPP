#include "PlatformWindows.h"

#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <shellapi.h>

#include <atomic>
#include <filesystem>
#include <iterator>
#include <string>

namespace
{
    constexpr UINT TrayIconId = 1;
    constexpr UINT TrayMessage = WM_APP + 77;

    constexpr UINT MenuToggle = 41001;
    constexpr UINT MenuSettings = 41002;
    constexpr UINT MenuExit = 41003;

    HWND g_window = nullptr;
    WNDPROC g_previousWndProc = nullptr;
    NOTIFYICONDATAW g_trayData{};
    std::atomic<int> g_pendingAction{
        static_cast<int>(PlatformWindows::TrayAction::None)
    };
    std::atomic<bool> g_overlayVisible{ true };

    void QueueAction(PlatformWindows::TrayAction action)
    {
        g_pendingAction.store(static_cast<int>(action));
    }

    void ShowTrayMenu(HWND hwnd)
    {
        POINT cursor{};
        GetCursorPos(&cursor);

        HMENU menu = CreatePopupMenu();
        if (menu == nullptr)
        {
            return;
        }

        const wchar_t* toggleText =
            g_overlayVisible.load() ? L"Hide overlay" : L"Show overlay";

        AppendMenuW(menu, MF_STRING, MenuToggle, toggleText);
        AppendMenuW(menu, MF_STRING, MenuSettings, L"Settings");
        AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);
        AppendMenuW(menu, MF_STRING, MenuExit, L"Exit");

        SetForegroundWindow(hwnd);

        const UINT command = TrackPopupMenu(
            menu,
            TPM_RIGHTBUTTON | TPM_RETURNCMD | TPM_NONOTIFY,
            cursor.x,
            cursor.y,
            0,
            hwnd,
            nullptr);

        DestroyMenu(menu);
        PostMessageW(hwnd, WM_NULL, 0, 0);

        switch (command)
        {
        case MenuToggle:
            QueueAction(PlatformWindows::TrayAction::ToggleVisibility);
            break;
        case MenuSettings:
            QueueAction(PlatformWindows::TrayAction::OpenSettings);
            break;
        case MenuExit:
            QueueAction(PlatformWindows::TrayAction::Exit);
            break;
        default:
            break;
        }
    }

    LRESULT CALLBACK OverlayWindowProcedure(
        HWND hwnd,
        UINT message,
        WPARAM wParam,
        LPARAM lParam)
    {
        if (message == TrayMessage)
        {
            if (lParam == WM_RBUTTONUP || lParam == WM_CONTEXTMENU)
            {
                ShowTrayMenu(hwnd);
                return 0;
            }

            if (lParam == WM_LBUTTONDBLCLK)
            {
                QueueAction(PlatformWindows::TrayAction::OpenSettings);
                return 0;
            }
        }

        return CallWindowProcW(
            g_previousWndProc,
            hwnd,
            message,
            wParam,
            lParam);
    }
}

namespace PlatformWindows
{
    void EnablePerMonitorDpiAwareness()
    {
        SetProcessDpiAwarenessContext(
            DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    }

    int DesktopWidth()
    {
        return GetSystemMetrics(SM_CXSCREEN);
    }

    int DesktopHeight()
    {
        return GetSystemMetrics(SM_CYSCREEN);
    }

    bool IsKeyDown(int virtualKey)
    {
        return (GetAsyncKeyState(virtualKey) & 0x8000) != 0;
    }

    void ConfigureOverlayWindow(void* nativeWindow)
    {
        HWND hwnd = static_cast<HWND>(nativeWindow);
        if (hwnd == nullptr)
        {
            return;
        }

        LONG_PTR extendedStyle = GetWindowLongPtrW(hwnd, GWL_EXSTYLE);
        extendedStyle &= ~static_cast<LONG_PTR>(WS_EX_APPWINDOW);
        extendedStyle |= WS_EX_TOOLWINDOW;
        SetWindowLongPtrW(hwnd, GWL_EXSTYLE, extendedStyle);

        SetWindowPos(
            hwnd,
            HWND_TOPMOST,
            0,
            0,
            0,
            0,
            SWP_NOMOVE |
            SWP_NOSIZE |
            SWP_NOACTIVATE |
            SWP_FRAMECHANGED);

        // Refresh taskbar/Alt+Tab state without stealing focus.
        ShowWindow(hwnd, SW_HIDE);
        ShowWindow(hwnd, SW_SHOWNOACTIVATE);
    }

    bool InitializeTray(void* nativeWindow)
    {
        HWND hwnd = static_cast<HWND>(nativeWindow);
        if (hwnd == nullptr)
        {
            return false;
        }

        g_window = hwnd;
        g_previousWndProc = reinterpret_cast<WNDPROC>(
            SetWindowLongPtrW(
                hwnd,
                GWLP_WNDPROC,
                reinterpret_cast<LONG_PTR>(OverlayWindowProcedure)));

        g_trayData = {};
        g_trayData.cbSize = sizeof(g_trayData);
        g_trayData.hWnd = hwnd;
        g_trayData.uID = TrayIconId;
        g_trayData.uFlags = NIF_MESSAGE | NIF_ICON | NIF_TIP;
        g_trayData.uCallbackMessage = TrayMessage;
        g_trayData.hIcon = LoadIconW(nullptr, IDI_APPLICATION);
        wcscpy_s(
            g_trayData.szTip,
            L"Roblox Safe Overlay V2");

        if (!Shell_NotifyIconW(NIM_ADD, &g_trayData))
        {
            return false;
        }

        g_trayData.uVersion = NOTIFYICON_VERSION_4;
        Shell_NotifyIconW(NIM_SETVERSION, &g_trayData);
        return true;
    }

    void UpdateTrayVisibility(bool overlayVisible)
    {
        g_overlayVisible.store(overlayVisible);
    }

    TrayAction PollTrayAction()
    {
        const int value = g_pendingAction.exchange(
            static_cast<int>(TrayAction::None));
        return static_cast<TrayAction>(value);
    }

    void ShutdownTray()
    {
        if (g_trayData.hWnd != nullptr)
        {
            Shell_NotifyIconW(NIM_DELETE, &g_trayData);
        }

        if (g_window != nullptr && g_previousWndProc != nullptr)
        {
            SetWindowLongPtrW(
                g_window,
                GWLP_WNDPROC,
                reinterpret_cast<LONG_PTR>(g_previousWndProc));
        }

        g_window = nullptr;
        g_previousWndProc = nullptr;
        g_trayData = {};
    }

    std::string ExecutableDirectory()
    {
        wchar_t pathBuffer[MAX_PATH]{};
        const DWORD length = GetModuleFileNameW(
            nullptr,
            pathBuffer,
            static_cast<DWORD>(std::size(pathBuffer)));

        if (length == 0)
        {
            return ".";
        }

        const std::filesystem::path executablePath(
            std::wstring(pathBuffer, length));

        return executablePath.parent_path().string();
    }
}
