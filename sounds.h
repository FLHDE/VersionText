#pragma once

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

// A configured sound effect. utfSoundId is 0 for standalone sounds; otherwise
// utfSoundId is the UTF nickname id and id the nickname id of the sound within
// that UTF.
struct SoundEntry
{
    UINT id;
    UINT utfSoundId;
};

// Parses the ini file that configures the sound effects.
void ParseSounds(LPCSTR iniPath);

// Plays the next sound effect. Sounds are picked randomly, or sequentially in
// file order when the "random_sounds" option is disabled. When both
// "random_sounds" and "shuffle_sounds" are enabled, sounds are drawn from a
// shuffled bag so that every sound is played once before any sound repeats.
void PlaySoundEffect();
