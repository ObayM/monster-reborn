/* the game's sound front end: a table of effects and one streamed music track, picked by handle */
#pragma once
#include "std.h"
#include "sound.h"

/* a handle is the kind in the top nibble and the row of the table below it */
#define AUDIO_KIND_MASK 0xf0000000u
#define AUDIO_EFFECT    0x10000000u
#define AUDIO_MUSIC     0x20000000u

/* a row of Sfx_Table (Sfx_Table) or Music_Table (Music_Table), both end with a NULL name */
typedef struct AudioFile {
    const char *name;           /* 0x00 */
    uint32_t loops;             /* 0x04 */
    uint32_t group;             /* 0x08  AUDIO_GROUP_ */
    int32_t volume;             /* 0x0c  0..127 */
} AudioFile;
_Static_assert(sizeof(AudioFile) == 0x10, "AudioFile");

enum { AUDIO_GROUP_EFFECTS = 1, AUDIO_GROUP_MUSIC = 2 };

/* one loaded effect, Sfx_Entries is Sfx_Count of these */
typedef struct SfxEntry {
    uint32_t tag;               /* 0x00  SFX_TAG */
    Sound *sound;               /* 0x04 */
    uint32_t group;             /* 0x08 */
    uint32_t cooldown;          /* 0x0c  frames before it can play again */
    uint32_t fade_frames;       /* 0x10  frames of fade left */
    int32_t fade_step;          /* 0x14  volume change per frame */
} SfxEntry;
_Static_assert(sizeof(SfxEntry) == 0x18, "SfxEntry");
_Static_assert(offsetof(SfxEntry, fade_frames) == 0x10, "SfxEntry.fade_frames");

#define SFX_TAG   0x57331001u
#define MUSIC_TAG 0x57331002u
