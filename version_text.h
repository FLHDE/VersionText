#pragma once

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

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

enum ClickType
{
    ClickType_LeftMouseButton = -1,
    ClickType_RightMouseButton = -2,
    ClickType_MiddleMouseButton = -3, // scroll wheel click
    ClickType_MouseButton4 = -4,
    ClickType_MouseButton5 = -5,
};

enum EventType
{
    EventType_Release = 1,
    EventType_Click = 2,
    EventType_DoubleClick = 3,
};

struct ClickEventInfo
{
    ClickType clickType;
    EventType eventType;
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
