#include "color_cycle.h"
#include "Freelancer.h"
#include "ini_reader.h"

#include <vector>

#define DEFAULT_COLOR_CYCLE_SECONDS 4.0
#define MIN_COLOR_CYCLE_SECONDS 0.1
#define MAX_CYCLE_STEP_SECONDS 0.5

double colorCycleSeconds = DEFAULT_COLOR_CYCLE_SECONDS;

std::vector<DWORD> cycleColors;

ColorCycleState colorCycleState;

// The main menu buttons share the version text's color cycle. Their objects are
// statically allocated by the game, so these pointers stay valid regardless of
// the menu that is currently shown.
static MainMenuButton* const mainMenuButtons[] =
{
    NEW_GAME_BUTTON,
    LOAD_GAME_BUTTON,
    MULTIPLAYER_BUTTON,
    OPTIONS_BUTTON,
    EXIT_BUTTON,
};

#define MAIN_MENU_BUTTON_COUNT (sizeof(mainMenuButtons) / sizeof(mainMenuButtons[0]))

DWORD mainMenuButtonColors[MAIN_MENU_BUTTON_COUNT];
bool mainMenuButtonColorsCaptured = false;
DWORD serverListButtonColor = 0;

static void PaintButtons(DWORD color)
{
    UINT i;
    for (i = 0; i < MAIN_MENU_BUTTON_COUNT; ++i)
        mainMenuButtons[i]->textColor = color;

    // The server list buttons share a single RGB global. Its fourth byte is
    // not a color channel, so leave it unchanged.
    SERVER_LIST_BUTTON_COLOR_RGB = (SERVER_LIST_BUTTON_COLOR_RGB & 0xFF000000) | (color & 0x00FFFFFF);
}

static void CaptureButtonColors()
{
    UINT i;
    for (i = 0; i < MAIN_MENU_BUTTON_COUNT; ++i)
        mainMenuButtonColors[i] = mainMenuButtons[i]->textColor;

    serverListButtonColor = SERVER_LIST_BUTTON_COLOR_RGB;
    mainMenuButtonColorsCaptured = true;
}

static void RestoreButtonColors()
{
    UINT i;

    if (!mainMenuButtonColorsCaptured)
        return;

    for (i = 0; i < MAIN_MENU_BUTTON_COUNT; ++i)
        mainMenuButtons[i]->textColor = mainMenuButtonColors[i];

    SERVER_LIST_BUTTON_COLOR_RGB = serverListButtonColor;
    mainMenuButtonColorsCaptured = false;
}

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
    if (cycleColors.empty())
        return HsvToRgba(hue, 1.0f, 1.0f);

    int colorCount = (int) cycleColors.size();

    float position = hue * (float) colorCount;
    int index = (int) position;

    if (index >= colorCount)
        index = colorCount - 1;

    float blend = position - (float) index;

    DWORD colorA = cycleColors[index];
    DWORD colorB = cycleColors[(index + 1) % colorCount];

    DWORD r = (DWORD) (((colorA & 0xFF) * (1.0f - blend) + (colorB & 0xFF) * blend) + 0.5f);
    DWORD g = (DWORD) ((((colorA >> 8) & 0xFF) * (1.0f - blend) + ((colorB >> 8) & 0xFF) * blend) + 0.5f);
    DWORD b = (DWORD) ((((colorA >> 16) & 0xFF) * (1.0f - blend) + ((colorB >> 16) & 0xFF) * blend) + 0.5f);

    return 0xFF000000 | r | (g << 8) | (b << 16);
}

void ParseCycleColors(LPCSTR iniPath)
{
    INI_Reader ini;

    if (!ini.open(iniPath))
        return;

    while (ini.read_header())
    {
        bool optionsHeader = ini.is_header("Options");
        bool colorsHeader = ini.is_header("Colors");

        while (ini.read_value())
        {
            if (optionsHeader)
            {
                if (ini.is_value("color_cycle_seconds"))
                {
                    double value = ini.get_value_float(0);

                    // Guard against zero or negative cycle times.
                    if (value < MIN_COLOR_CYCLE_SECONDS)
                        value = DEFAULT_COLOR_CYCLE_SECONDS;

                    colorCycleSeconds = value;
                }

                continue;
            }

            if (!colorsHeader || !ini.is_value("color"))
                continue;

            int r = ini.get_value_int(0);
            int g = ini.get_value_int(1);
            int b = ini.get_value_int(2);

            if (r < 0) r = 0; else if (r > 255) r = 255;
            if (g < 0) g = 0; else if (g > 255) g = 255;
            if (b < 0) b = 0; else if (b > 255) b = 255;

            cycleColors.push_back(0xFF000000 | (DWORD) r | ((DWORD) g << 8) | ((DWORD) b << 16));
        }
    }

    ini.close();
}

bool UpdateColorCycle(DWORD& color)
{
    if (!colorCycleState.active)
        return false;

    // Clamp the frame time so a long stall (e.g. a loading pause) doesn't jump
    // the cycle, and guard against a negative delta pushing hue backwards.
    double deltaTime = GetDeltaTime();

    if (deltaTime < 0.0)
        deltaTime = 0.0;
    else if (deltaTime > MAX_CYCLE_STEP_SECONDS)
        deltaTime = MAX_CYCLE_STEP_SECONDS;

    colorCycleState.hue += (float) (deltaTime / colorCycleSeconds);

    while (colorCycleState.hue >= 1.0f)
        colorCycleState.hue -= 1.0f;

    color = ColorFromHue(colorCycleState.hue);
    PaintButtons(color);
    return true;
}

void ToggleColorCycle(DWORD currentColor, DWORD& color)
{
    if (colorCycleState.active)
    {
        // Deactivate the effect and restore the original color.
        colorCycleState.active = false;
        color = colorCycleState.originalColor;
        RestoreButtonColors();
    }
    else
    {
        // Activate the effect, starting at the first configured color.
        CaptureButtonColors();
        colorCycleState.originalColor = currentColor;
        colorCycleState.hue = 0.0f;
        colorCycleState.active = true;
        color = ColorFromHue(colorCycleState.hue);
        PaintButtons(color);
    }
}

void ClearColorCycle()
{
    colorCycleState.active = false;
    colorCycleState.hue = 0.0f;
    RestoreButtonColors();
}
