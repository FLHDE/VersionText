#pragma once

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

// Parses the ini file that configures the sound effects.
void InitSounds(LPCSTR iniPath);

// Plays a random sound out of all configured sound effects.
void PlayRandomSound();
