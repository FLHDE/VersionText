#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "utils.h"
#include "version_text.h"
#include "Freelancer.h"
#include "color_cycle.h"
#include "sounds.h"

DWORD versionVftable[45];

VersionTextControl* (VersionTextControl::*Destruct_Original)(BYTE flag);
void (VersionTextControl::*OnFrameUpdate_Original)();
bool (VersionTextControl::*OnClick_Original)(const ClickEventInfo& cei);

VersionTextControl* CreateVersionTextControl_Hook(LPCSTR name, LPCSTR controlType, PVOID parent, PVOID iniReader)
{
    VersionTextControl* versionText = (VersionTextControl*) CreateUiControl(name, controlType, parent, iniReader);

    if (versionText)
    {
        memcpy(versionVftable, versionText->vftable, sizeof(versionVftable));
        versionText->vftable = versionVftable;

        Destruct_Original = HookCustomVfTable(versionVftable, 0x0, &VersionTextControl::Destruct_Hook);
        OnFrameUpdate_Original = HookCustomVfTable(versionVftable, 0x34, &VersionTextControl::OnFrameUpdate_Hook);
        OnClick_Original = HookCustomVfTable(versionVftable, 0x4C, &VersionTextControl::OnClick_Hook);

        versionText->clickable = true; // allow the OnClick (0x4C) function to be called
        versionText->hoverEffect = false; // disable the yellow pulse effect when hovering the mouse over the text
    }

    return versionText;
}

void Init()
{
    LPCSTR iniPath = "VersionText.ini";
    ParseCycleColors(iniPath);
    ParseSounds(iniPath);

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

    // 0.03 is actually a bit too large for the version text, but since the main menu buttons use the same value
    // and it's a bit inconvenient to use a different value for the main menu version text, I just left it at 0.03.
    // Additionally, I didn't want to make the server menu version text smaller to keep the height consistent with the main menu version text.
    #define MAIN_VER_TEXT_SCALING_VALUE_LD_ADDR 0x5745D9
    #define MAIN_VER_TEXT_SCALING_VALUE_ST_ADDR 0x5745E6
    PatchMem(MAIN_VER_TEXT_SCALING_VALUE_LD_ADDR, "\x0F\x1F\x40\x00", 4); // nop
    PatchMem(MAIN_VER_TEXT_SCALING_VALUE_ST_ADDR, "\xD9\x05\x7C\x20", 4); // fld [<float_0.03>]

    #define SRV_VER_TEXT_SCALING_VALUE_LD_ADDR 0x56DD8D
    #define SRV_VER_TEXT_SCALING_VALUE_ST_ADDR 0x56DD97
    PatchMem(SRV_VER_TEXT_SCALING_VALUE_LD_ADDR, "\x0F\x1F\x40\x00", 4); // nop
    PatchMem(SRV_VER_TEXT_SCALING_VALUE_ST_ADDR, "\xD9\x05\x7C\x20", 4); // fld [<float_0.03>]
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
    ClearColorCycle();

    return (this->*Destruct_Original)(flag);
}

void VersionTextControl::OnFrameUpdate_Hook()
{
    (this->*OnFrameUpdate_Original)();

    DWORD cycleColor;
    if (UpdateColorCycle(cycleColor))
        color = cycleColor;
}

bool VersionTextControl::OnClick_Hook(const ClickEventInfo &cei)
{
    // Check for left mouse click.
    if (cei.clickType == ClickType_LeftMouseButton &&
        (cei.eventType == EventType_Click || cei.eventType == EventType_DoubleClick))
    {
        if (IsShiftPressed())
        {
            DWORD cycleColor;
            ToggleColorCycle(color, cycleColor);
            color = cycleColor;
        }

        if (IsCtrlPressed())
        {
            PlaySoundEffect();
        }
    }

    return (this->*OnClick_Original)(cei);
}
