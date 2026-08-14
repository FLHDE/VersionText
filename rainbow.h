#pragma once

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

// Parses the ini file that configures the colors cycled through by the rainbow effect.
void InitRainbow(LPCSTR iniPath);

// Advances the cycle using the game's delta time. Returns true when the effect is
// active and the color should be applied, storing it in color.
bool UpdateRainbow(DWORD& color);

// Toggles the effect. On activation, currentColor is stored so it can be restored
// on deactivation. The color to apply is stored in color.
void ToggleRainbow(DWORD currentColor, DWORD& color);

// Resets the effect state. Call from the destructor hook.
void ClearRainbow();
