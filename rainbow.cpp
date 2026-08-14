#include "rainbow.h"
#include "Freelancer.h"
#include "ini_reader.h"

#define RAINBOW_CYCLE_SECONDS 2.0
#define MAX_RAINBOW_COLORS 32

DWORD rainbowColors[MAX_RAINBOW_COLORS];
int rainbowColorCount = 0;

// Only one version text control exists at a time (either the main menu's or the
// server list menu's), so a single global state suffices.
struct RainbowState
{
    bool active;
    float hue; // 0.0 - 1.0, wraps around
    DWORD originalColor;
};

RainbowState rainbowState;

static DWORD HsvToRgba(float hue, float saturation, float value)
{
    float r, g, b;

    int sector = (int) (hue * 6.0f);
    float f = hue * 6.0f - sector;
    float p = value * (1.0f - saturation);
    float q = value * (1.0f - f * saturation);
    float t = value * (1.0f - (1.0f - f) * saturation);

    switch (sector % 6)
    {
        case 0: r = value; g = t; b = p; break;
        case 1: r = q; g = value; b = p; break;
        case 2: r = p; g = value; b = t; break;
        case 3: r = p; g = q; b = value; break;
        case 4: r = t; g = p; b = value; break;
        default: r = value; g = p; b = q; break;
    }

    return 0xFF000000 | ((DWORD) (r * 255.0f + 0.5f)) | ((DWORD) (g * 255.0f + 0.5f) << 8) | ((DWORD) (b * 255.0f + 0.5f) << 16);
}

static DWORD ColorFromHue(float hue)
{
    if (rainbowColorCount == 0)
        return HsvToRgba(hue, 1.0f, 1.0f);

    float position = hue * (float) rainbowColorCount;
    int index = (int) position;

    if (index >= rainbowColorCount)
        index = rainbowColorCount - 1;

    float blend = position - (float) index;

    DWORD colorA = rainbowColors[index];
    DWORD colorB = rainbowColors[(index + 1) % rainbowColorCount];

    DWORD r = (DWORD) (((colorA & 0xFF) * (1.0f - blend) + (colorB & 0xFF) * blend) + 0.5f);
    DWORD g = (DWORD) ((((colorA >> 8) & 0xFF) * (1.0f - blend) + ((colorB >> 8) & 0xFF) * blend) + 0.5f);
    DWORD b = (DWORD) ((((colorA >> 16) & 0xFF) * (1.0f - blend) + ((colorB >> 16) & 0xFF) * blend) + 0.5f);

    return 0xFF000000 | r | (g << 8) | (b << 16);
}

static void ParseRainbowColors(LPCSTR iniPath)
{
    INI_Reader ini;

    if (!ini.open(iniPath))
        return;

    while (ini.read_header())
    {
        bool colorsHeader = ini.is_header("Colors");

        while (ini.read_value())
        {
            if (!colorsHeader || !ini.is_value("color") || rainbowColorCount >= MAX_RAINBOW_COLORS)
                continue;

            int r = ini.get_value_int(0);
            int g = ini.get_value_int(1);
            int b = ini.get_value_int(2);

            if (r < 0) r = 0; else if (r > 255) r = 255;
            if (g < 0) g = 0; else if (g > 255) g = 255;
            if (b < 0) b = 0; else if (b > 255) b = 255;

            rainbowColors[rainbowColorCount++] = 0xFF000000 | (DWORD) r | ((DWORD) g << 8) | ((DWORD) b << 16);
        }
    }

    ini.close();
}

void InitRainbow(LPCSTR iniPath)
{
    ParseRainbowColors(iniPath);
}

bool UpdateRainbow(DWORD& color)
{
    if (!rainbowState.active)
        return false;

    rainbowState.hue += (float) (GetDeltaTime() / RAINBOW_CYCLE_SECONDS);

    while (rainbowState.hue >= 1.0f)
        rainbowState.hue -= 1.0f;

    color = ColorFromHue(rainbowState.hue);
    return true;
}

void ToggleRainbow(DWORD currentColor, DWORD& color)
{
    if (rainbowState.active)
    {
        // Deactivate the rainbow effect and restore the original color.
        rainbowState.active = false;
        color = rainbowState.originalColor;
    }
    else
    {
        // Activate the rainbow effect, starting at the first configured color.
        rainbowState.originalColor = currentColor;
        rainbowState.hue = 0.0f;
        rainbowState.active = true;
        color = ColorFromHue(rainbowState.hue);
    }
}

void ClearRainbow()
{
    rainbowState.active = false;
    rainbowState.hue = 0.0f;
}
