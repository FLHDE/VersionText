#pragma once

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

struct VersionTextControl;

// Parses the ini file that configures the colors cycled through by the rainbow effect.
void InitRainbow(LPCSTR iniPath);

// Advances the cycle using the game's delta time. Returns true when the effect is
// active and the color should be applied, storing it in color.
bool UpdateRainbow(const VersionTextControl* control, DWORD& color);

// Toggles the effect for the given control. On activation, currentColor is stored
// so it can be restored on deactivation. Returns true and stores the color to apply
// in color when the toggle was performed.
bool ToggleRainbow(const VersionTextControl* control, DWORD currentColor, DWORD& color);

// Releases all state held for the control. Call from the destructor hook.
void ClearRainbow(const VersionTextControl* control);
