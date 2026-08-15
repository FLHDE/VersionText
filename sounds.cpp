#include "sounds.h"
#include "Freelancer.h"
#include "ini_reader.h"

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
                SoundEntry entry;
                entry.id = CreateID(ini.get_value_string());
                entry.utfSoundId = 0;
                sounds.push_back(entry);
            }
            else if (ini.is_value("utf_sound"))
            {
                // A utf_sound value consists of the UTF nickname followed by the
                // nickname of the sound within that UTF.
                SoundEntry entry;
                entry.id = CreateID(ini.get_value_string(0));
                entry.utfSoundId = CreateID(ini.get_value_string(1));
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
