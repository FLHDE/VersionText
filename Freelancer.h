#pragma once

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

// Declarations of Freelancer's internal functions that this plugin calls.
// The definitions import them from the game binary, see Freelancer.cpp.

PVOID CreateUiControl(LPCSTR name, LPCSTR controlType, PVOID parent, PVOID iniReader);
double GetDeltaTime();

struct VoiceUtf
{
    virtual void func_00();
    virtual void func_04();
    virtual void func_08();
    virtual void func_0C();
    virtual void func_10();
    virtual LPVOID CreateSound(UINT id);
};

LPVOID CreateSound(const UINT& id);
bool PlaySound(LPVOID sound, PBYTE flags, LPVOID soundSrc);
VoiceUtf* GetVoiceUtf(UINT id);
