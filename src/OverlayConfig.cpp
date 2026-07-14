#include "OverlayConfig.h"

#include <algorithm>
#include <fstream>
#include <sstream>
#include <string>

namespace
{
    bool ParseBool(const std::string& value, bool fallback)
    {
        if (value == "1" ||
            value == "true" ||
            value == "TRUE")
        {
            return true;
        }

        if (value == "0" ||
            value == "false" ||
            value == "FALSE")
        {
            return false;
        }

        return fallback;
    }

    float ClampFloat(
        float value,
        float minimum,
        float maximum)
    {
        return std::max(
            minimum,
            std::min(value, maximum));
    }
}

OverlayConfig LoadOverlayConfig(const std::string& path)
{
    OverlayConfig config{};

    std::ifstream input(path);
    if (!input)
    {
        return config;
    }

    std::string line;

    while (std::getline(input, line))
    {
        const std::size_t separator =
            line.find('=');

        if (separator == std::string::npos)
        {
            continue;
        }

        const std::string key =
            line.substr(0, separator);

        const std::string value =
            line.substr(separator + 1);

        try
        {
            if (key == "showClock")
                config.showClock =
                    ParseBool(value, config.showClock);
            else if (key == "showFps")
                config.showFps =
                    ParseBool(value, config.showFps);
            else if (key == "showSystem")
                config.showSystem =
                    ParseBool(value, config.showSystem);
            else if (key == "showKeys")
                config.showKeys =
                    ParseBool(value, config.showKeys);
            else if (key == "showSession")
                config.showSession =
                    ParseBool(value, config.showSession);
            else if (key == "shaderEnabled")
                config.shaderEnabled =
                    ParseBool(value, config.shaderEnabled);
            else if (key == "trackRoblox")
                config.trackRoblox =
                    ParseBool(value, config.trackRoblox);
            else if (key == "opacity")
                config.opacity =
                    std::stof(value);
            else if (key == "scale")
                config.scale =
                    std::stof(value);
            else if (key == "themeIndex")
                config.themeIndex =
                    std::stoi(value);
            else if (key == "corner")
                config.corner =
                    std::stoi(value);
            else if (key == "useCustomPosition")
                config.useCustomPosition =
                    ParseBool(
                        value,
                        config.useCustomPosition);
            else if (key == "normalizedX")
                config.normalizedX =
                    std::stof(value);
            else if (key == "normalizedY")
                config.normalizedY =
                    std::stof(value);
        }
        catch (...)
        {
            // Ignore a malformed line and preserve defaults.
        }
    }

    config.opacity =
        ClampFloat(config.opacity, 0.35f, 1.0f);
    config.scale =
        ClampFloat(config.scale, 0.75f, 1.40f);
    config.themeIndex =
        std::clamp(config.themeIndex, 0, 3);
    config.corner =
        std::clamp(config.corner, 0, 3);
    config.normalizedX =
        ClampFloat(config.normalizedX, 0.0f, 1.0f);
    config.normalizedY =
        ClampFloat(config.normalizedY, 0.0f, 1.0f);

    return config;
}

bool SaveOverlayConfig(
    const OverlayConfig& config,
    const std::string& path)
{
    std::ofstream output(
        path,
        std::ios::trunc);

    if (!output)
    {
        return false;
    }

    output
        << "showClock=" << config.showClock << '\n'
        << "showFps=" << config.showFps << '\n'
        << "showSystem=" << config.showSystem << '\n'
        << "showKeys=" << config.showKeys << '\n'
        << "showSession=" << config.showSession << '\n'
        << "shaderEnabled=" << config.shaderEnabled << '\n'
        << "trackRoblox=" << config.trackRoblox << '\n'
        << "opacity=" << config.opacity << '\n'
        << "scale=" << config.scale << '\n'
        << "themeIndex=" << config.themeIndex << '\n'
        << "corner=" << config.corner << '\n'
        << "useCustomPosition="
        << config.useCustomPosition << '\n'
        << "normalizedX=" << config.normalizedX << '\n'
        << "normalizedY=" << config.normalizedY << '\n';

    return static_cast<bool>(output);
}
