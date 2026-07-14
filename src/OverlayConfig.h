#pragma once

#include <string>

struct OverlayConfig
{
    bool showClock = true;
    bool showFps = true;
    bool showSystem = false;
    bool showKeys = false;
    bool showSession = false;
    bool shaderEnabled = true;
    bool trackRoblox = true;

    float opacity = 0.88f;
    float scale = 1.0f;

    int themeIndex = 0;
    int corner = 1;

    bool useCustomPosition = false;
    float normalizedX = 0.75f;
    float normalizedY = 0.04f;
};

OverlayConfig LoadOverlayConfig(const std::string& path);
bool SaveOverlayConfig(
    const OverlayConfig& config,
    const std::string& path);
