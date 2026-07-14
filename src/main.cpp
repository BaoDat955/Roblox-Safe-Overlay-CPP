#include "raylib.h"

#include "OverlayConfig.h"
#include "PlatformWindows.h"
#include "RobloxWindowTracker.h"
#include "SystemStats.h"

#include <algorithm>
#include <array>
#include <chrono>
#include <cstdio>
#include <ctime>
#include <filesystem>
#include <string>

namespace
{
    struct Theme
    {
        const char* name;
        Color accentA;
        Color accentB;
        Color text;
        Color muted;
        Color panel;
    };

    constexpr std::array<Theme, 4> Themes{{
        {
            "CYAN",
            { 35, 220, 255, 255 },
            { 95, 85, 255, 255 },
            { 242, 250, 255, 255 },
            { 165, 190, 207, 255 },
            { 8, 16, 28, 225 }
        },
        {
            "VIOLET",
            { 190, 75, 255, 255 },
            { 255, 70, 150, 255 },
            { 255, 245, 255, 255 },
            { 207, 174, 214, 255 },
            { 20, 8, 30, 225 }
        },
        {
            "LIME",
            { 95, 255, 120, 255 },
            { 25, 205, 185, 255 },
            { 245, 255, 245, 255 },
            { 174, 213, 185, 255 },
            { 7, 23, 18, 225 }
        },
        {
            "SUNSET",
            { 255, 155, 45, 255 },
            { 255, 65, 85, 255 },
            { 255, 250, 240, 255 },
            { 225, 190, 175, 255 },
            { 30, 13, 10, 225 }
        }
    }};

    struct Hotkey
    {
        bool previous = false;

        bool pressed(int virtualKey)
        {
            const bool current =
                PlatformWindows::IsKeyDown(virtualKey);

            const bool result =
                current && !previous;

            previous = current;
            return result;
        }
    };

    float ClampFloat(
        float value,
        float minimum,
        float maximum)
    {
        return std::max(
            minimum,
            std::min(value, maximum));
    }

    Color WithAlpha(Color color, float opacity)
    {
        color.a = static_cast<unsigned char>(
            ClampFloat(opacity, 0.0f, 1.0f) *
            static_cast<float>(color.a));

        return color;
    }

    void DrawTextSimple(
        const std::string& text,
        Vector2 position,
        float size,
        Color color)
    {
        DrawTextEx(
            GetFontDefault(),
            text.c_str(),
            position,
            size,
            1.0f,
            color);
    }

    std::string FormatClock()
    {
        const auto now =
            std::chrono::system_clock::now();

        const std::time_t time =
            std::chrono::system_clock::to_time_t(now);

        std::tm local{};
        localtime_s(&local, &time);

        char buffer[32]{};
        std::strftime(
            buffer,
            sizeof(buffer),
            "%H:%M:%S",
            &local);

        return buffer;
    }

    std::string FormatDuration(double seconds)
    {
        const int total =
            static_cast<int>(seconds);

        const int hours = total / 3600;
        const int minutes =
            (total % 3600) / 60;
        const int remainingSeconds =
            total % 60;

        char buffer[32]{};
        std::snprintf(
            buffer,
            sizeof(buffer),
            "%02d:%02d:%02d",
            hours,
            minutes,
            remainingSeconds);

        return buffer;
    }

    bool IsInside(
        Vector2 point,
        Rectangle rectangle)
    {
        return CheckCollisionPointRec(
            point,
            rectangle);
    }

    bool UiButton(
        Rectangle rectangle,
        const std::string& label,
        const Theme& theme,
        bool selected = false)
    {
        const Vector2 mouse =
            GetMousePosition();

        const bool hovered =
            IsInside(mouse, rectangle);

        Color fill{
            17, 24, 34, 245
        };

        if (selected)
        {
            fill = WithAlpha(
                theme.accentA,
                0.72f);
        }
        else if (hovered)
        {
            fill = Color{
                28, 39, 52, 250
            };
        }

        DrawRectangleRounded(
            rectangle,
            0.22f,
            8,
            fill);

        DrawRectangleRoundedLinesEx(
            rectangle,
            0.22f,
            8,
            selected ? 2.0f : 1.0f,
            selected
                ? theme.accentA
                : Color{ 85, 105, 122, 150 });

        const float fontSize = 16.0f;

        const Vector2 measured =
            MeasureTextEx(
                GetFontDefault(),
                label.c_str(),
                fontSize,
                1.0f);

        DrawTextSimple(
            label,
            {
                rectangle.x +
                    (rectangle.width - measured.x) * 0.5f,
                rectangle.y +
                    (rectangle.height - measured.y) * 0.5f
            },
            fontSize,
            selected
                ? Color{ 4, 10, 16, 255 }
                : theme.text);

        return hovered &&
            IsMouseButtonReleased(
                MOUSE_BUTTON_LEFT);
    }

    bool UiToggle(
        Rectangle rectangle,
        const std::string& label,
        bool& value,
        const Theme& theme)
    {
        const Vector2 mouse =
            GetMousePosition();

        const bool hovered =
            IsInside(mouse, rectangle);

        DrawRectangleRounded(
            rectangle,
            0.16f,
            8,
            hovered
                ? Color{ 22, 31, 42, 242 }
                : Color{ 13, 20, 29, 232 });

        DrawTextSimple(
            label,
            {
                rectangle.x + 13.0f,
                rectangle.y + 10.0f
            },
            16.0f,
            theme.text);

        Rectangle switchBackground{
            rectangle.x +
                rectangle.width - 52.0f,
            rectangle.y + 8.0f,
            39.0f,
            23.0f
        };

        DrawRectangleRounded(
            switchBackground,
            0.50f,
            12,
            value
                ? WithAlpha(
                    theme.accentA,
                    0.88f)
                : Color{ 60, 72, 84, 220 });

        const float knobX =
            value
                ? switchBackground.x + 21.0f
                : switchBackground.x + 3.0f;

        DrawCircle(
            static_cast<int>(knobX + 8.0f),
            static_cast<int>(
                switchBackground.y + 11.5f),
            8.0f,
            value
                ? Color{ 5, 12, 18, 255 }
                : Color{ 210, 218, 225, 255 });

        if (hovered &&
            IsMouseButtonReleased(
                MOUSE_BUTTON_LEFT))
        {
            value = !value;
            return true;
        }

        return false;
    }

    void DrawKeyBadge(
        Rectangle rectangle,
        const char* label,
        bool active,
        const Theme& theme,
        float opacity)
    {
        DrawRectangleRounded(
            rectangle,
            0.25f,
            8,
            active
                ? WithAlpha(
                    theme.accentA,
                    0.84f * opacity)
                : Color{
                    13,
                    20,
                    28,
                    static_cast<unsigned char>(
                        220.0f * opacity)
                });

        DrawRectangleRoundedLinesEx(
            rectangle,
            0.25f,
            8,
            active ? 2.0f : 1.0f,
            active
                ? WithAlpha(
                    theme.accentA,
                    opacity)
                : Color{
                    85,
                    105,
                    122,
                    static_cast<unsigned char>(
                        130.0f * opacity)
                });

        const float fontSize =
            13.0f * rectangle.height / 27.0f;

        const Vector2 measured =
            MeasureTextEx(
                GetFontDefault(),
                label,
                fontSize,
                1.0f);

        DrawTextSimple(
            label,
            {
                rectangle.x +
                    (rectangle.width - measured.x) * 0.5f,
                rectangle.y +
                    (rectangle.height - measured.y) * 0.5f
            },
            fontSize,
            active
                ? Color{ 4, 10, 16, 255 }
                : WithAlpha(
                    theme.text,
                    opacity));
    }

    float CalculateCardHeight(
        const OverlayConfig& config)
    {
        float height = 58.0f;

        if (config.showClock ||
            config.showFps)
        {
            height += 37.0f;
        }

        if (config.showSystem)
        {
            height += 36.0f;
        }

        if (config.showSession)
        {
            height += 26.0f;
        }

        if (config.showKeys)
        {
            height += 43.0f;
        }

        return std::max(height, 76.0f);
    }

    Rectangle CalculateCardRectangle(
        const OverlayConfig& config,
        int width,
        int height)
    {
        const float cardWidth =
            318.0f * config.scale;

        const float cardHeight =
            CalculateCardHeight(config) *
            config.scale;

        const float margin =
            18.0f * config.scale;

        float x = margin;
        float y = margin;

        if (config.useCustomPosition)
        {
            const float availableWidth =
                std::max(
                    0.0f,
                    static_cast<float>(width) -
                    cardWidth);

            const float availableHeight =
                std::max(
                    0.0f,
                    static_cast<float>(height) -
                    cardHeight);

            x = config.normalizedX *
                availableWidth;

            y = config.normalizedY *
                availableHeight;
        }
        else
        {
            switch (config.corner)
            {
            case 0:
                x = margin;
                y = margin;
                break;
            case 1:
                x = static_cast<float>(width) -
                    cardWidth - margin;
                y = margin;
                break;
            case 2:
                x = margin;
                y = static_cast<float>(height) -
                    cardHeight - margin;
                break;
            case 3:
                x = static_cast<float>(width) -
                    cardWidth - margin;
                y = static_cast<float>(height) -
                    cardHeight - margin;
                break;
            default:
                break;
            }
        }

        x = ClampFloat(
            x,
            0.0f,
            std::max(
                0.0f,
                static_cast<float>(width) -
                cardWidth));

        y = ClampFloat(
            y,
            0.0f,
            std::max(
                0.0f,
                static_cast<float>(height) -
                cardHeight));

        return {
            x,
            y,
            cardWidth,
            cardHeight
        };
    }

    void DrawShaderCard(
        Shader shader,
        Texture2D pixelTexture,
        Rectangle rectangle,
        int timeLocation,
        int resolutionLocation,
        int accentALocation,
        int accentBLocation,
        int intensityLocation,
        float elapsed,
        const Theme& theme,
        float opacity)
    {
        if (shader.id == 0)
        {
            DrawRectangleRounded(
                rectangle,
                0.055f,
                12,
                WithAlpha(
                    theme.panel,
                    opacity));

            return;
        }

        const float resolution[2]{
            rectangle.width,
            rectangle.height
        };

        const float accentA[4]{
            theme.accentA.r / 255.0f,
            theme.accentA.g / 255.0f,
            theme.accentA.b / 255.0f,
            1.0f
        };

        const float accentB[4]{
            theme.accentB.r / 255.0f,
            theme.accentB.g / 255.0f,
            theme.accentB.b / 255.0f,
            1.0f
        };

        const float intensity =
            0.94f * opacity;

        SetShaderValue(
            shader,
            timeLocation,
            &elapsed,
            SHADER_UNIFORM_FLOAT);

        SetShaderValue(
            shader,
            resolutionLocation,
            resolution,
            SHADER_UNIFORM_VEC2);

        SetShaderValue(
            shader,
            accentALocation,
            accentA,
            SHADER_UNIFORM_VEC4);

        SetShaderValue(
            shader,
            accentBLocation,
            accentB,
            SHADER_UNIFORM_VEC4);

        SetShaderValue(
            shader,
            intensityLocation,
            &intensity,
            SHADER_UNIFORM_FLOAT);

        BeginShaderMode(shader);

        DrawTexturePro(
            pixelTexture,
            { 0.0f, 0.0f, 1.0f, 1.0f },
            rectangle,
            { 0.0f, 0.0f },
            0.0f,
            WHITE);

        EndShaderMode();
    }

    void DrawOverlayCard(
        const Rectangle& card,
        const OverlayConfig& config,
        const Theme& theme,
        const SystemSnapshot& stats,
        bool robloxAttached,
        bool editMode,
        double sessionSeconds,
        Shader shader,
        Texture2D pixelTexture,
        int timeLocation,
        int resolutionLocation,
        int accentALocation,
        int accentBLocation,
        int intensityLocation,
        float elapsed)
    {
        const float opacity =
            config.opacity;

        if (config.shaderEnabled)
        {
            DrawShaderCard(
                shader,
                pixelTexture,
                card,
                timeLocation,
                resolutionLocation,
                accentALocation,
                accentBLocation,
                intensityLocation,
                elapsed,
                theme,
                opacity);
        }
        else
        {
            DrawRectangleRounded(
                card,
                0.055f,
                12,
                WithAlpha(
                    theme.panel,
                    opacity));
        }

        DrawRectangleRoundedLinesEx(
            card,
            0.055f,
            12,
            editMode ? 2.5f : 1.0f,
            editMode
                ? WithAlpha(
                    theme.accentA,
                    opacity)
                : Color{
                    100,
                    120,
                    136,
                    static_cast<unsigned char>(
                        105.0f * opacity)
                });

        const float scale =
            config.scale;

        const float left =
            card.x + 16.0f * scale;

        float y =
            card.y + 13.0f * scale;

        DrawCircleV(
            {
                left + 5.0f * scale,
                y + 7.0f * scale
            },
            4.5f * scale,
            robloxAttached
                ? Color{ 75, 255, 135, 255 }
                : Color{ 255, 170, 65, 255 });

        DrawTextSimple(
            "ROBLOX OVERLAY",
            {
                left + 17.0f * scale,
                y - 2.0f * scale
            },
            17.0f * scale,
            WithAlpha(
                theme.text,
                opacity));

        const std::string modeText =
            robloxAttached
                ? "ATTACHED"
                : "DESKTOP";

        const Vector2 modeSize =
            MeasureTextEx(
                GetFontDefault(),
                modeText.c_str(),
                12.0f * scale,
                1.0f);

        DrawTextSimple(
            modeText,
            {
                card.x +
                    card.width -
                    modeSize.x -
                    15.0f * scale,
                y + 1.0f * scale
            },
            12.0f * scale,
            WithAlpha(
                theme.accentA,
                opacity));

        y += 34.0f * scale;

        if (config.showClock ||
            config.showFps)
        {
            if (config.showClock)
            {
                DrawTextSimple(
                    FormatClock(),
                    { left, y },
                    22.0f * scale,
                    WithAlpha(
                        theme.text,
                        opacity));
            }

            if (config.showFps)
            {
                const std::string fpsText =
                    std::to_string(GetFPS()) +
                    " FPS";

                const Vector2 fpsSize =
                    MeasureTextEx(
                        GetFontDefault(),
                        fpsText.c_str(),
                        16.0f * scale,
                        1.0f);

                DrawTextSimple(
                    fpsText,
                    {
                        card.x +
                            card.width -
                            fpsSize.x -
                            15.0f * scale,
                        y + 4.0f * scale
                    },
                    16.0f * scale,
                    WithAlpha(
                        theme.muted,
                        opacity));
            }

            y += 37.0f * scale;
        }

        if (config.showSystem)
        {
            char systemText[128]{};

            if (stats.batteryPercent >= 0)
            {
                std::snprintf(
                    systemText,
                    sizeof(systemText),
                    "CPU %.0f%%   RAM %.0f%%   BAT %d%%%s",
                    stats.cpuPercent,
                    stats.memoryPercent,
                    stats.batteryPercent,
                    stats.charging ? "+" : "");
            }
            else
            {
                std::snprintf(
                    systemText,
                    sizeof(systemText),
                    "CPU %.0f%%   RAM %.0f%%",
                    stats.cpuPercent,
                    stats.memoryPercent);
            }

            DrawTextSimple(
                systemText,
                { left, y },
                14.0f * scale,
                WithAlpha(
                    theme.muted,
                    opacity));

            y += 36.0f * scale;
        }

        if (config.showSession)
        {
            DrawTextSimple(
                std::string("Session  ") +
                    FormatDuration(sessionSeconds),
                { left, y },
                14.0f * scale,
                WithAlpha(
                    theme.muted,
                    opacity));

            y += 26.0f * scale;
        }

        if (config.showKeys)
        {
            const float badgeHeight =
                27.0f * scale;

            const float badgeWidth =
                27.0f * scale;

            const float gap =
                4.0f * scale;

            float keyX = left;

            DrawKeyBadge(
                { keyX, y, badgeWidth, badgeHeight },
                "W",
                PlatformWindows::IsKeyDown('W'),
                theme,
                opacity);

            keyX += badgeWidth + gap;

            DrawKeyBadge(
                { keyX, y, badgeWidth, badgeHeight },
                "A",
                PlatformWindows::IsKeyDown('A'),
                theme,
                opacity);

            keyX += badgeWidth + gap;

            DrawKeyBadge(
                { keyX, y, badgeWidth, badgeHeight },
                "S",
                PlatformWindows::IsKeyDown('S'),
                theme,
                opacity);

            keyX += badgeWidth + gap;

            DrawKeyBadge(
                { keyX, y, badgeWidth, badgeHeight },
                "D",
                PlatformWindows::IsKeyDown('D'),
                theme,
                opacity);

            keyX += badgeWidth + gap;

            DrawKeyBadge(
                {
                    keyX,
                    y,
                    51.0f * scale,
                    badgeHeight
                },
                "SPACE",
                PlatformWindows::IsKeyDown(
                    PlatformWindows::Space),
                theme,
                opacity);

            keyX += 51.0f * scale + gap;

            DrawKeyBadge(
                {
                    keyX,
                    y,
                    37.0f * scale,
                    badgeHeight
                },
                "LMB",
                PlatformWindows::IsKeyDown(
                    PlatformWindows::MouseLeft),
                theme,
                opacity);

            keyX += 37.0f * scale + gap;

            DrawKeyBadge(
                {
                    keyX,
                    y,
                    37.0f * scale,
                    badgeHeight
                },
                "RMB",
                PlatformWindows::IsKeyDown(
                    PlatformWindows::MouseRight),
                theme,
                opacity);
        }

        if (editMode)
        {
            const std::string help =
                "DRAG TO MOVE - F7 TO LOCK";

            const Vector2 helpSize =
                MeasureTextEx(
                    GetFontDefault(),
                    help.c_str(),
                    12.0f * scale,
                    1.0f);

            DrawTextSimple(
                help,
                {
                    card.x +
                        (card.width - helpSize.x) * 0.5f,
                    card.y +
                        card.height -
                        18.0f * scale
                },
                12.0f * scale,
                WithAlpha(
                    theme.accentA,
                    opacity));
        }
    }

    bool DrawSettingsPanel(
        OverlayConfig& config,
        const Theme& theme,
        bool& settingsOpen,
        bool& editMode)
    {
        bool changed = false;

        const float panelWidth = 540.0f;
        const float panelHeight = 562.0f;

        Rectangle panel{
            (GetScreenWidth() - panelWidth) * 0.5f,
            (GetScreenHeight() - panelHeight) * 0.5f,
            panelWidth,
            panelHeight
        };

        DrawRectangleRounded(
            panel,
            0.035f,
            12,
            Color{ 8, 13, 20, 248 });

        DrawRectangleRoundedLinesEx(
            panel,
            0.035f,
            12,
            2.0f,
            theme.accentA);

        DrawTextSimple(
            "OVERLAY SETTINGS",
            {
                panel.x + 22.0f,
                panel.y + 18.0f
            },
            23.0f,
            theme.text);

        DrawTextSimple(
            "Changes are saved automatically",
            {
                panel.x + 22.0f,
                panel.y + 49.0f
            },
            14.0f,
            theme.muted);

        const float columnGap = 12.0f;
        const float innerWidth =
            panel.width - 44.0f;

        const float columnWidth =
            (innerWidth - columnGap) * 0.5f;

        const float leftX =
            panel.x + 22.0f;

        const float rightX =
            leftX + columnWidth + columnGap;

        float leftY =
            panel.y + 83.0f;

        float rightY =
            panel.y + 83.0f;

        const float rowHeight = 40.0f;
        const float rowGap = 7.0f;

        changed |= UiToggle(
            {
                leftX,
                leftY,
                columnWidth,
                rowHeight
            },
            "Clock",
            config.showClock,
            theme);

        leftY += rowHeight + rowGap;

        changed |= UiToggle(
            {
                leftX,
                leftY,
                columnWidth,
                rowHeight
            },
            "Overlay FPS",
            config.showFps,
            theme);

        leftY += rowHeight + rowGap;

        changed |= UiToggle(
            {
                leftX,
                leftY,
                columnWidth,
                rowHeight
            },
            "CPU / RAM / Battery",
            config.showSystem,
            theme);

        leftY += rowHeight + rowGap;

        changed |= UiToggle(
            {
                leftX,
                leftY,
                columnWidth,
                rowHeight
            },
            "Keyboard display",
            config.showKeys,
            theme);

        leftY += rowHeight + rowGap;

        changed |= UiToggle(
            {
                leftX,
                leftY,
                columnWidth,
                rowHeight
            },
            "Session timer",
            config.showSession,
            theme);

        changed |= UiToggle(
            {
                rightX,
                rightY,
                columnWidth,
                rowHeight
            },
            "Aurora shader",
            config.shaderEnabled,
            theme);

        rightY += rowHeight + rowGap;

        changed |= UiToggle(
            {
                rightX,
                rightY,
                columnWidth,
                rowHeight
            },
            "Follow Roblox window",
            config.trackRoblox,
            theme);

        rightY += rowHeight + rowGap;

        DrawTextSimple(
            std::string("Theme: ") +
                Themes[config.themeIndex].name,
            {
                rightX,
                rightY + 10.0f
            },
            16.0f,
            theme.text);

        rightY += rowHeight + rowGap;

        if (UiButton(
                {
                    rightX,
                    rightY,
                    (columnWidth - 8.0f) * 0.5f,
                    38.0f
                },
                "Previous",
                theme))
        {
            config.themeIndex =
                (config.themeIndex + 3) % 4;

            changed = true;
        }

        if (UiButton(
                {
                    rightX +
                        (columnWidth - 8.0f) * 0.5f +
                        8.0f,
                    rightY,
                    (columnWidth - 8.0f) * 0.5f,
                    38.0f
                },
                "Next",
                theme))
        {
            config.themeIndex =
                (config.themeIndex + 1) % 4;

            changed = true;
        }

        const float controlsY =
            panel.y + 336.0f;

        DrawTextSimple(
            TextFormat(
                "Opacity: %.0f%%",
                config.opacity * 100.0f),
            {
                panel.x + 22.0f,
                controlsY
            },
            16.0f,
            theme.text);

        if (UiButton(
                {
                    panel.x + 22.0f,
                    controlsY + 27.0f,
                    52.0f,
                    37.0f
                },
                "-",
                theme))
        {
            config.opacity =
                ClampFloat(
                    config.opacity - 0.05f,
                    0.35f,
                    1.0f);

            changed = true;
        }

        if (UiButton(
                {
                    panel.x + 81.0f,
                    controlsY + 27.0f,
                    52.0f,
                    37.0f
                },
                "+",
                theme))
        {
            config.opacity =
                ClampFloat(
                    config.opacity + 0.05f,
                    0.35f,
                    1.0f);

            changed = true;
        }

        DrawTextSimple(
            TextFormat(
                "Scale: %.0f%%",
                config.scale * 100.0f),
            {
                panel.x + 164.0f,
                controlsY
            },
            16.0f,
            theme.text);

        if (UiButton(
                {
                    panel.x + 164.0f,
                    controlsY + 27.0f,
                    52.0f,
                    37.0f
                },
                "-",
                theme))
        {
            config.scale =
                ClampFloat(
                    config.scale - 0.05f,
                    0.75f,
                    1.40f);

            changed = true;
        }

        if (UiButton(
                {
                    panel.x + 223.0f,
                    controlsY + 27.0f,
                    52.0f,
                    37.0f
                },
                "+",
                theme))
        {
            config.scale =
                ClampFloat(
                    config.scale + 0.05f,
                    0.75f,
                    1.40f);

            changed = true;
        }

        DrawTextSimple(
            "Position preset",
            {
                panel.x + 306.0f,
                controlsY
            },
            16.0f,
            theme.text);

        constexpr std::array<const char*, 4>
            cornerLabels{
                "TL", "TR", "BL", "BR"
            };

        for (int index = 0;
             index < 4;
             ++index)
        {
            if (UiButton(
                    {
                        panel.x +
                            306.0f +
                            index * 50.0f,
                        controlsY + 27.0f,
                        43.0f,
                        37.0f
                    },
                    cornerLabels[index],
                    theme,
                    !config.useCustomPosition &&
                        config.corner == index))
            {
                config.corner = index;
                config.useCustomPosition = false;
                changed = true;
            }
        }

        const float actionY =
            panel.y + 437.0f;

        if (UiButton(
                {
                    panel.x + 22.0f,
                    actionY,
                    156.0f,
                    42.0f
                },
                editMode
                    ? "Lock position"
                    : "Drag position",
                theme,
                editMode))
        {
            editMode = !editMode;
            settingsOpen = false;
            changed = true;
        }

        if (UiButton(
                {
                    panel.x + 190.0f,
                    actionY,
                    156.0f,
                    42.0f
                },
                "Reset defaults",
                theme))
        {
            config = OverlayConfig{};
            changed = true;
        }

        if (UiButton(
                {
                    panel.x + 358.0f,
                    actionY,
                    160.0f,
                    42.0f
                },
                "Done",
                theme,
                true))
        {
            settingsOpen = false;
        }

        DrawTextSimple(
            "F7 move  |  F8 settings  |  F9 hide  |  F10 theme  |  F11 tracking  |  F12 exit",
            {
                panel.x + 22.0f,
                panel.y + panel.height - 51.0f
            },
            13.0f,
            theme.muted);

        DrawTextSimple(
            "Tray icon: right-click for Show / Settings / Exit",
            {
                panel.x + 22.0f,
                panel.y + panel.height - 28.0f
            },
            13.0f,
            theme.muted);

        return changed;
    }
}

int main()
{
    PlatformWindows::EnablePerMonitorDpiAwareness();

    const int initialWidth =
        PlatformWindows::DesktopWidth();

    const int initialHeight =
        PlatformWindows::DesktopHeight();

    SetConfigFlags(
        FLAG_WINDOW_TRANSPARENT |
        FLAG_WINDOW_UNDECORATED |
        FLAG_WINDOW_TOPMOST |
        FLAG_WINDOW_MOUSE_PASSTHROUGH |
        FLAG_WINDOW_ALWAYS_RUN |
        FLAG_MSAA_4X_HINT);

    InitWindow(
        initialWidth,
        initialHeight,
        "Roblox Safe Overlay V2");

    SetWindowPosition(0, 0);
    SetExitKey(KEY_NULL);
    SetTargetFPS(120);

    void* nativeWindow =
        GetWindowHandle();

    PlatformWindows::ConfigureOverlayWindow(
        nativeWindow);

    PlatformWindows::InitializeTray(
        nativeWindow);

    const std::filesystem::path configPath =
        std::filesystem::path(
            PlatformWindows::ExecutableDirectory()) /
        "overlay_config.ini";

    OverlayConfig config =
        LoadOverlayConfig(
            configPath.string());

    Image pixelImage =
        GenImageColor(1, 1, WHITE);

    Texture2D pixelTexture =
        LoadTextureFromImage(pixelImage);

    UnloadImage(pixelImage);

    Shader shader{};

    if (FileExists("shaders/aurora.fs"))
    {
        shader = LoadShader(
            nullptr,
            "shaders/aurora.fs");
    }
    else if (FileExists("../shaders/aurora.fs"))
    {
        shader = LoadShader(
            nullptr,
            "../shaders/aurora.fs");
    }

    const int timeLocation =
        shader.id
            ? GetShaderLocation(
                shader,
                "time")
            : -1;

    const int resolutionLocation =
        shader.id
            ? GetShaderLocation(
                shader,
                "resolution")
            : -1;

    const int accentALocation =
        shader.id
            ? GetShaderLocation(
                shader,
                "accentA")
            : -1;

    const int accentBLocation =
        shader.id
            ? GetShaderLocation(
                shader,
                "accentB")
            : -1;

    const int intensityLocation =
        shader.id
            ? GetShaderLocation(
                shader,
                "intensity")
            : -1;

    RobloxWindowTracker robloxTracker;
    SystemStats systemStats;

    bool running = true;
    bool overlayVisible = true;
    bool settingsOpen = false;
    bool editMode = false;
    bool dragging = false;
    bool interactiveApplied = false;
    bool robloxAttached = false;
    bool configDirty = false;

    Vector2 dragOffset{};

    Hotkey keyF7;
    Hotkey keyF8;
    Hotkey keyF9;
    Hotkey keyF10;
    Hotkey keyF11;
    Hotkey keyF12;
    Hotkey keyEscape;

    const double sessionStart =
        GetTime();

    double lastRobloxRefresh = -10.0;
    double lastConfigChange = 0.0;

    int previousWidth = initialWidth;
    int previousHeight = initialHeight;

    while (running && !WindowShouldClose())
    {
        const double now =
            GetTime();

        const PlatformWindows::TrayAction
            trayAction =
                PlatformWindows::PollTrayAction();

        switch (trayAction)
        {
        case PlatformWindows::TrayAction::ToggleVisibility:
            overlayVisible = !overlayVisible;
            settingsOpen = false;
            editMode = false;
            break;

        case PlatformWindows::TrayAction::OpenSettings:
            overlayVisible = true;
            settingsOpen = true;
            editMode = false;
            SetWindowFocused();
            break;

        case PlatformWindows::TrayAction::Exit:
            running = false;
            break;

        case PlatformWindows::TrayAction::None:
        default:
            break;
        }

        if (keyF12.pressed(
                PlatformWindows::F12))
        {
            running = false;
        }

        if (keyF9.pressed(
                PlatformWindows::F9))
        {
            overlayVisible = !overlayVisible;
            settingsOpen = false;
            editMode = false;
        }

        if (keyF8.pressed(
                PlatformWindows::F8))
        {
            overlayVisible = true;
            settingsOpen = !settingsOpen;
            editMode = false;

            if (settingsOpen)
            {
                SetWindowFocused();
            }
        }

        if (keyF7.pressed(
                PlatformWindows::F7))
        {
            overlayVisible = true;
            editMode = !editMode;
            settingsOpen = false;

            if (editMode)
            {
                SetWindowFocused();
            }
        }

        if (keyF10.pressed(
                PlatformWindows::F10))
        {
            config.themeIndex =
                (config.themeIndex + 1) %
                static_cast<int>(Themes.size());

            configDirty = true;
            lastConfigChange = now;
        }

        if (keyF11.pressed(
                PlatformWindows::F11))
        {
            config.trackRoblox =
                !config.trackRoblox;

            configDirty = true;
            lastConfigChange = now;
        }

        if (keyEscape.pressed(
                PlatformWindows::Escape))
        {
            settingsOpen = false;
            editMode = false;
        }

        const bool interactive =
            settingsOpen || editMode;

        if (interactive != interactiveApplied)
        {
            if (interactive)
            {
                ClearWindowState(
                    FLAG_WINDOW_MOUSE_PASSTHROUGH);

                SetWindowFocused();
            }
            else
            {
                SetWindowState(
                    FLAG_WINDOW_MOUSE_PASSTHROUGH);

                dragging = false;
            }

            interactiveApplied = interactive;
        }

        PlatformWindows::UpdateTrayVisibility(
            overlayVisible);

        if (config.trackRoblox &&
            now - lastRobloxRefresh >= 0.50)
        {
            lastRobloxRefresh = now;

            const bool found =
                robloxTracker.refresh();

            robloxAttached = found;

            if (found)
            {
                const RobloxClientArea& area =
                    robloxTracker.area();

                const Vector2 currentPosition =
                    GetWindowPosition();

                if (static_cast<int>(
                        currentPosition.x) != area.x ||
                    static_cast<int>(
                        currentPosition.y) != area.y)
                {
                    SetWindowPosition(
                        area.x,
                        area.y);
                }

                if (GetScreenWidth() != area.width ||
                    GetScreenHeight() != area.height)
                {
                    SetWindowSize(
                        area.width,
                        area.height);
                }
            }
            else
            {
                const int desktopWidth =
                    PlatformWindows::DesktopWidth();

                const int desktopHeight =
                    PlatformWindows::DesktopHeight();

                const Vector2 currentPosition =
                    GetWindowPosition();

                if (currentPosition.x != 0.0f ||
                    currentPosition.y != 0.0f)
                {
                    SetWindowPosition(0, 0);
                }

                if (GetScreenWidth() != desktopWidth ||
                    GetScreenHeight() != desktopHeight)
                {
                    SetWindowSize(
                        desktopWidth,
                        desktopHeight);
                }
            }
        }
        else if (!config.trackRoblox)
        {
            robloxAttached = false;

            const int desktopWidth =
                PlatformWindows::DesktopWidth();

            const int desktopHeight =
                PlatformWindows::DesktopHeight();

            const Vector2 currentPosition =
                GetWindowPosition();

            if (currentPosition.x != 0.0f ||
                currentPosition.y != 0.0f)
            {
                SetWindowPosition(0, 0);
            }

            if (GetScreenWidth() != desktopWidth ||
                GetScreenHeight() != desktopHeight)
            {
                SetWindowSize(
                    desktopWidth,
                    desktopHeight);
            }
        }

        const int width =
            GetScreenWidth();

        const int height =
            GetScreenHeight();

        if (width != previousWidth ||
            height != previousHeight)
        {
            previousWidth = width;
            previousHeight = height;
        }

        const SystemSnapshot& stats =
            systemStats.update();

        Rectangle card =
            CalculateCardRectangle(
                config,
                width,
                height);

        if (editMode && overlayVisible)
        {
            const Vector2 mouse =
                GetMousePosition();

            if (IsMouseButtonPressed(
                    MOUSE_BUTTON_LEFT) &&
                IsInside(mouse, card))
            {
                dragging = true;

                dragOffset = {
                    mouse.x - card.x,
                    mouse.y - card.y
                };
            }

            if (!IsMouseButtonDown(
                    MOUSE_BUTTON_LEFT))
            {
                dragging = false;
            }

            if (dragging)
            {
                const float desiredX =
                    ClampFloat(
                        mouse.x - dragOffset.x,
                        0.0f,
                        std::max(
                            0.0f,
                            static_cast<float>(width) -
                            card.width));

                const float desiredY =
                    ClampFloat(
                        mouse.y - dragOffset.y,
                        0.0f,
                        std::max(
                            0.0f,
                            static_cast<float>(height) -
                            card.height));

                const float availableWidth =
                    std::max(
                        1.0f,
                        static_cast<float>(width) -
                        card.width);

                const float availableHeight =
                    std::max(
                        1.0f,
                        static_cast<float>(height) -
                        card.height);

                config.useCustomPosition = true;
                config.normalizedX =
                    desiredX / availableWidth;
                config.normalizedY =
                    desiredY / availableHeight;

                configDirty = true;
                lastConfigChange = now;

                card =
                    CalculateCardRectangle(
                        config,
                        width,
                        height);
            }
        }

        BeginDrawing();
        ClearBackground(BLANK);

        if (overlayVisible)
        {
            const Theme& theme =
                Themes[config.themeIndex];

            DrawOverlayCard(
                card,
                config,
                theme,
                stats,
                robloxAttached,
                editMode,
                now - sessionStart,
                shader,
                pixelTexture,
                timeLocation,
                resolutionLocation,
                accentALocation,
                accentBLocation,
                intensityLocation,
                static_cast<float>(now));

            if (settingsOpen)
            {
                if (DrawSettingsPanel(
                        config,
                        theme,
                        settingsOpen,
                        editMode))
                {
                    configDirty = true;
                    lastConfigChange = now;
                }
            }
        }

        EndDrawing();

        if (configDirty &&
            now - lastConfigChange >= 0.45)
        {
            SaveOverlayConfig(
                config,
                configPath.string());

            configDirty = false;
        }
    }

    SaveOverlayConfig(
        config,
        configPath.string());

    PlatformWindows::ShutdownTray();

    if (shader.id != 0)
    {
        UnloadShader(shader);
    }

    UnloadTexture(pixelTexture);
    CloseWindow();

    return 0;
}
