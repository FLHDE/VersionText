#pragma once

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

// Declarations of Freelancer's internal functions that this plugin calls.
// The definitions import them from the game binary, see Freelancer.cpp.

PVOID CreateUiControl(LPCSTR name, LPCSTR controlType, PVOID parent, PVOID iniReader);
double GetDeltaTime();

struct VoiceUtf
{
    virtual void Vftable_x00();
    virtual void Vftable_x04();
    virtual void Vftable_x08();
    virtual void Vftable_x0C();
    virtual void Vftable_x10();
    virtual LPVOID CreateSound(UINT id);
};

LPVOID CreateSound(const UINT& id);
bool PlaySound(LPVOID sound, PBYTE flags, LPVOID soundSrc);
VoiceUtf* GetVoiceUtf(UINT id);
