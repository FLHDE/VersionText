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

struct MainMenuButton
{
    BYTE x00[0xCC];
    DWORD textColor; // 0xCC
};

#define NEW_GAME_BUTTON ((MainMenuButton*) 0x67B804)
#define LOAD_GAME_BUTTON ((MainMenuButton*) 0x67B8F4)
#define MULTIPLAYER_BUTTON ((MainMenuButton*) 0x67B9E4)
#define OPTIONS_BUTTON ((MainMenuButton*) 0x67BAD4)
#define EXIT_BUTTON ((MainMenuButton*) 0x67BBC4)

#define SERVER_LIST_BUTTON_COLOR_RGB (*(PDWORD) 0x67DBAD)
