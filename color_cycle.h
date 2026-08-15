#pragma once

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

// State of the color cycle effect. Only one version text control exists at a
// time, so a single global instance suffices.
struct ColorCycleState
{
    bool active;
    float hue; // 0.0 - 1.0, wraps around
    DWORD originalColor;
};

// Parses the ini file that configures the colors cycled through by the effect.
void ParseCycleColors(LPCSTR iniPath);

// Advances the cycle using the game's delta time. Returns true when the effect
// is active and the color should be applied, storing it in color.
bool UpdateColorCycle(DWORD& color);

// Toggles the effect. On activation, currentColor is stored so it can be
// restored on deactivation. The color to apply is stored in color.
void ToggleColorCycle(DWORD currentColor, DWORD& color);

// Resets the effect state. Call from the destructor hook.
void ClearColorCycle();
