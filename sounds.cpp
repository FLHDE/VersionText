#include "sounds.h"
#include "Freelancer.h"
#include "ini_reader.h"

#include <stdlib.h>
#include <vector>

std::vector<SoundEntry> sounds;
int nextSoundIndex = 0;
bool randomSounds = true;
bool shuffleSounds = false;

// Indices of the sounds that haven't been played yet in the current shuffle round.
std::vector<int> shuffleBag;
int lastShuffledIndex = -1;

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
                else if (ini.is_value("shuffle_sounds"))
                    shuffleSounds = ini.get_value_bool();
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

// Picks the next sound from a shuffled bag so that every sound is played once
// before any sound repeats, and no sound plays twice in a row between rounds.
static int NextShuffledIndex(int soundCount)
{
    if (shuffleBag.empty())
    {
        int i;

        for (i = 0; i < soundCount; ++i)
            shuffleBag.push_back(i);

        // Fisher-Yates shuffle.
        for (i = soundCount - 1; i > 0; --i)
        {
            int j = rand() % (i + 1);
            int temp = shuffleBag[i];
            shuffleBag[i] = shuffleBag[j];
            shuffleBag[j] = temp;
        }

        // Sounds are taken from the back. Prevent the new round from starting
        // with the sound that ended the previous round.
        if (soundCount > 1 && shuffleBag.back() == lastShuffledIndex)
        {
            int temp = shuffleBag.back();
            shuffleBag.back() = shuffleBag.front();
            shuffleBag.front() = temp;
        }
    }

    int index = shuffleBag.back();
    shuffleBag.pop_back();
    lastShuffledIndex = index;
    return index;
}

void PlaySoundEffect()
{
    if (sounds.empty())
        return;

    int soundCount = (int) sounds.size();

    int index;
    if (!randomSounds)
        index = nextSoundIndex;
    else if (shuffleSounds)
        index = NextShuffledIndex(soundCount);
    else
        index = rand() % soundCount;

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
