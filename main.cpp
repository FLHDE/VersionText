#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "utils.h"
#include "fl_func.h"

DWORD versionVftable[45];

struct KeyMapInfo
{
    BYTE x00[0x8];
    DWORD controlCharacterFlags; // 0x8
    DWORD x0C;
    WCHAR enteredKey; // 0x10
};

#define FL_KEY_MAP_INFO ((KeyMapInfo*) 0x67C278)

static bool IsShiftPressed()
{
    return (FL_KEY_MAP_INFO->controlCharacterFlags & (1 << 0)) == (1 << 0);
}

static bool IsCtrlPressed()
{
    return (FL_KEY_MAP_INFO->controlCharacterFlags & (1 << 2)) == (1 << 2);
}

struct ClickEventInfo
{
    DWORD clickType; // -1 = left mouse button, -2 = right mouse button
    DWORD eventType; // 1 = click, 2 = release
};

struct VersionTextControl
{
    PDWORD vftable;     // 0x0
    BYTE x04[0x344];    // 0x4
    DWORD color;        // 0x348 (RGBA)
    BYTE x34C[0x10];    // 0x34C
    bool clickable;     // 0x35C
    BYTE x35D[0x23];    // 0x35d
    bool hoverEffect;   // 0x380
    // 0x32c and 0x330 are clickable area width and height

    VersionTextControl* Destruct_Hook(BYTE flag);
    void OnFrameUpdate_Hook();
    bool OnClick_Hook(const ClickEventInfo& cei);
};

VersionTextControl* (VersionTextControl::*Destruct_Original)(BYTE flag);
void (VersionTextControl::*OnFrameUpdate_Original)();
bool (VersionTextControl::*OnClick_Original)(const ClickEventInfo& cei);

FL_FUNC(PVOID CreateUiControl(LPCSTR name, LPCSTR controlType, PVOID parent, PVOID iniReader), 0x59DB20)

VersionTextControl* CreateVersionTextControl_Hook(LPCSTR name, LPCSTR controlType, PVOID parent, PVOID iniReader)
{
    VersionTextControl* result = (VersionTextControl*) CreateUiControl(name, controlType, parent, iniReader);

    if (result)
    {
        memcpy(versionVftable, result->vftable, sizeof(versionVftable));
        result->vftable = versionVftable;

        Destruct_Original = HookCustomVfTable(versionVftable, 0x0, &VersionTextControl::Destruct_Hook);
        OnFrameUpdate_Original = HookCustomVfTable(versionVftable, 0x34, &VersionTextControl::OnFrameUpdate_Hook);
        OnClick_Original = HookCustomVfTable(versionVftable, 0x4C, &VersionTextControl::OnClick_Hook);

        result->clickable = true; // allow the OnClick (0x4C) function to be called
        result->hoverEffect = false; // disable the yellow pulse effect when hovering the mouse over the text
    }

    return result;
}

void Init()
{
    #define CREATE_MAIN_MENU_VERSION_TEXT_CONTROL_ADDR 0x57482E
    #define CREATE_SERVER_LIST_VERSION_TEXT_CONTROL_ADDR 0x56DD57

    SetRelPointer(CREATE_MAIN_MENU_VERSION_TEXT_CONTROL_ADDR + 1, CreateVersionTextControl_Hook);
    SetRelPointer(CREATE_SERVER_LIST_VERSION_TEXT_CONTROL_ADDR + 1, CreateVersionTextControl_Hook);

    // There is a bug in the Main Menu where the clickable height of the buttons scale with the resolution.
    // As a result, on high resolutions the clickable height becomes so large that it overlaps the clickable area of the buttons below.
    // The version text actually suffers from the same issue, but since it's normally not clickable, it's not a problem.
    // There exists a Freelancer.exe patch that fixes the clickable area and it works for the main menu version text as well.
    // The HD Edition has it applied. However, the fix doesn't work for the version text in the server list menu.
    // Just in case other mods don't have these patches applied, we apply both here dynamically.
    #define MAIN_VER_TEXT_SCALING_VALUE_LD_ADDR 0x5745D9
    #define MAIN_VER_TEXT_SCALING_VALUE_ST_ADDR 0x5745E6
    PatchMem(MAIN_VER_TEXT_SCALING_VALUE_LD_ADDR, "\x0F\x1F\x40\x00", 4);
    PatchMem(MAIN_VER_TEXT_SCALING_VALUE_ST_ADDR, "\xD9\x05\x7C\x20", 4);

    #define SRV_VER_TEXT_SCALING_VALUE_LD_ADDR 0x56DD8D
    #define SRV_VER_TEXT_SCALING_VALUE_ST_ADDR 0x56DD97
    PatchMem(SRV_VER_TEXT_SCALING_VALUE_LD_ADDR, "\x0F\x1F\x40\x00", 4);
    PatchMem(SRV_VER_TEXT_SCALING_VALUE_ST_ADDR, "\xD9\x05\x7C\x20", 4);
}

BOOL WINAPI DllMain(HINSTANCE hinstDLL, DWORD fdwReason, LPVOID lpReserved)
{
    if (fdwReason == DLL_PROCESS_ATTACH)
    {
        DisableThreadLibraryCalls(hinstDLL);
        Init();
    }

    return TRUE;
}

VersionTextControl *VersionTextControl::Destruct_Hook(BYTE flag)
{
    return (this->*Destruct_Original)(flag);
}

void VersionTextControl::OnFrameUpdate_Hook()
{
    (this->*OnFrameUpdate_Original)();
}

bool VersionTextControl::OnClick_Hook(const ClickEventInfo &cei)
{
    if (cei.eventType == 2) // click?
    {
        if (IsShiftPressed())
        {
            color = 0xFFFFFFFF;
        }
        else if (IsCtrlPressed())
        {
            color = 0x55FF55FF;
        }
    }

    return (this->*OnClick_Original)(cei);
}
