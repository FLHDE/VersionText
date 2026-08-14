#pragma once

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

// Parses the ini file that configures the sound effects.
void ParseSounds(LPCSTR iniPath);

// Plays the next sound effect. Sounds are picked randomly, or sequentially in
// file order when the "random_sounds" option is disabled.
void PlaySoundEffect();
