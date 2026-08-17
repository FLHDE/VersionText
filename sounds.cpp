#include "sounds.h"
#include "Freelancer.h"
#include "ini_reader.h"

#include <stdlib.h>
#include <vector>

std::vector<SoundEntry> sounds;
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

            if (!soundsHeader)
                continue;

            if (ini.is_value("sound"))
            {
                UINT soundId = CreateID(ini.get_value_string(0));

                SoundEntry entry;
                entry.id = soundId;
                entry.utfSoundId = 0;

                // An optional second parameter turns the entry into a UTF sound:
                // "sound = sound_name, utf_name"
                if (ini.get_num_parameters() >= 2)
                {
                    entry.id = CreateID(ini.get_value_string(1));
                    entry.utfSoundId = soundId;
                }

                sounds.push_back(entry);
            }
        }
    }

    ini.close();
}

void PlaySoundEffect()
{
    if (sounds.empty())
        return;

    int soundCount = (int) sounds.size();

    int index = randomSounds ? (rand() % soundCount) : nextSoundIndex;

    LPVOID sound = NULL;

    if (sounds[index].utfSoundId)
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
        PlaySound(sound, NULL, NULL);
}
