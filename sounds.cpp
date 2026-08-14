#include "sounds.h"
#include "Freelancer.h"
#include "ini_reader.h"

#include <stdlib.h>

#define MAX_SOUNDS 32

struct SoundEntry
{
    bool utfSound;
    UINT id;          // standalone sound nickname id, or the UTF nickname id
    UINT utfSoundId;  // sound nickname id within the UTF, only when utfSound
};

SoundEntry sounds[MAX_SOUNDS];
int soundCount = 0;
int nextSoundIndex = 0;
bool randomSounds = true;

void ParseSounds(LPCSTR iniPath)
{
    INI_Reader ini;

    if (!ini.open(iniPath))
        return;

    while (ini.read_header())
    {
        bool optionsHeader = ini.is_header("Options");
        bool soundsHeader = ini.is_header("Sounds");

        while (ini.read_value())
        {
            if (optionsHeader)
            {
                if (ini.is_value("random_sounds"))
                    randomSounds = ini.get_value_bool();
                continue;
            }

            if (!soundsHeader || soundCount >= MAX_SOUNDS)
                continue;

            if (ini.is_value("sound"))
            {
                sounds[soundCount].utfSound = false;
                sounds[soundCount].id = CreateID(ini.get_value_string());
                ++soundCount;
            }
            else if (ini.is_value("utf_sound"))
            {
                // A utf_sound value consists of the UTF nickname followed by the
                // nickname of the sound within that UTF.
                sounds[soundCount].utfSound = true;
                sounds[soundCount].id = CreateID(ini.get_value_string(0));
                sounds[soundCount].utfSoundId = CreateID(ini.get_value_string(1));
                ++soundCount;
            }
        }
    }

    ini.close();
}

void PlaySoundEffect()
{
    if (soundCount == 0)
        return;

    int index = randomSounds ? (rand() % soundCount) : nextSoundIndex;

    LPVOID sound = 0;

    if (sounds[index].utfSound)
    {
        VoiceUtf* utf = GetVoiceUtf(sounds[index].id);
        if (utf)
            sound = utf->CreateSound(sounds[index].utfSoundId);
    }
    else
    {
        sound = CreateSound(sounds[index].id);
    }

    if (!randomSounds)
        nextSoundIndex = (nextSoundIndex + 1) % soundCount;

    if (sound)
        PlaySound(sound, 0, 0);
}
