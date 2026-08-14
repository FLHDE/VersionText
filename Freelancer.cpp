#include "Freelancer.h"
#include "fl_func.h"

FL_FUNC(PVOID CreateUiControl(LPCSTR name, LPCSTR controlType, PVOID parent, PVOID iniReader), 0x59DB20)
FL_FUNC(double GetDeltaTime(), 0x42D680)

FL_FUNC(LPVOID CreateSound(const UINT& id), 0x42AE40)
FL_FUNC(bool PlaySound(LPVOID sound, PBYTE flags, LPVOID soundSrc), 0x4285F0)
FL_FUNC(VoiceUtf* GetVoiceUtf(UINT id), 0x430AB0)
