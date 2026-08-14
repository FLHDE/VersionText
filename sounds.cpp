#include "sounds.h"
#include "Freelancer.h"
#include "ini_reader.h"

#include <stdlib.h>

#define MAX_SOUNDS 32

// Standalone sound nickname ids and UTF sound nickname id pairs.
UINT soundIds[MAX_SOUNDS];
UINT utfIds[MAX_SOUNDS];
UINT utfSoundIds[MAX_SOUNDS];
int soundCount = 0;
int utfSoundCount = 0;

static void ParseSounds(LPCSTR iniPath)
{
    INI_Reader ini;

    if (!ini.open(iniPath))
        return;

    while (ini.read_header())
    {
        bool soundsHeader = ini.is_header("Sounds");

        while (ini.read_value())
        {
            if (!soundsHeader)
                continue;

            if (ini.is_value("sound") && soundCount < MAX_SOUNDS)
            {
                soundIds[soundCount++] = CreateID(ini.get_value_string(0));
            }
            else if (ini.is_value("utf_sound") && utfSoundCount < MAX_SOUNDS)
            {
                // A utf_sound value consists of the UTF nickname followed by the
                // nickname of the sound within that UTF.
                utfIds[utfSoundCount] = CreateID(ini.get_value_string(0));
                utfSoundIds[utfSoundCount] = CreateID(ini.get_value_string(1));
                ++utfSoundCount;
            }
        }
    }

    ini.close();
}

void InitSounds(LPCSTR iniPath)
{
    ParseSounds(iniPath);
    srand(GetTickCount());
}

void PlayRandomSound()
{
    int total = soundCount + utfSoundCount;

    if (total == 0)
        return;

    int index = rand() % total;

    LPVOID sound = 0;

    if (index < soundCount)
    {
        sound = CreateSound(soundIds[index]);
    }
    else
    {
        int utfIndex = index - soundCount;

        VoiceUtf* utf = GetVoiceUtf(utfIds[utfIndex]);
        if (utf)
            sound = utf->CreateSound(utfSoundIds[utfIndex]);
    }

    if (sound)
        PlaySound(sound, 0, 0);
}
