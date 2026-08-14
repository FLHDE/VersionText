#pragma once

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

// Declarations of Freelancer's internal functions that this plugin calls.
// The definitions import them from the game binary, see Freelancer.cpp.

PVOID CreateUiControl(LPCSTR name, LPCSTR controlType, PVOID parent, PVOID iniReader);
double GetDeltaTime();
