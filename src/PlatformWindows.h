#pragma once

#include <string>

namespace PlatformWindows
{
    enum VirtualKey
    {
        MouseLeft = 0x01,
        MouseRight = 0x02,
        Escape = 0x1B,
        Space = 0x20,
        F7 = 0x76,
        F8 = 0x77,
        F9 = 0x78,
        F10 = 0x79,
        F11 = 0x7A,
        F12 = 0x7B
    };

    enum class TrayAction
    {
        None,
        ToggleVisibility,
        OpenSettings,
        Exit
    };

    void EnablePerMonitorDpiAwareness();
    int DesktopWidth();
    int DesktopHeight();
    bool IsKeyDown(int virtualKey);

    void ConfigureOverlayWindow(void* nativeWindow);
    bool InitializeTray(void* nativeWindow);
    void UpdateTrayVisibility(bool overlayVisible);
    TrayAction PollTrayAction();
    void ShutdownTray();

    std::string ExecutableDirectory();
}
