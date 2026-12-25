/* DirectSound sounds (vtable Sound_Vtable) and a list of them loaded by name (SoundList_Vtable) */
#pragma once
#include "asset_list.h"

typedef struct Sound {
    uint32_t vtbl;              /* 0x00 */
    uint32_t buffer;            /* 0x04  IDirectSoundBuffer */
    String name;                /* 0x08 */
    int32_t delay;              /* 0x18  frames until it plays */
    uint8_t looping;            /* 0x1c */
    uint32_t bytes_per_second;  /* 0x20 */
    uint32_t duration_ms;       /* 0x24 */
    SharedRef source;           /* 0x28 */
} Sound;
_Static_assert(sizeof(Sound) == 0x38, "Sound");
_Static_assert(offsetof(Sound, delay) == 0x18, "Sound.delay");
_Static_assert(offsetof(Sound, source) == 0x28, "Sound.source");

typedef struct SoundSlot {
    uint8_t owns;               /* 0x00 */
    Sound *sound;               /* 0x04 */
} SoundSlot;

typedef struct SoundList {
    AssetList list;             /* 0x00 */
    Vector sounds;              /* 0x5c  of SoundSlot */
} SoundList;
_Static_assert(sizeof(SoundList) == 0x6c, "SoundList");

enum {
    SOUND_DELETE = 0x00,
    SOUND_LOAD_BY_NAME = 0x04,
    SOUND_PLAY_FROM_START = 0x0c,
    SOUND_TICK_DELAY = 0x10,
    SOUND_FADE_OUT = 0x14,
    SOUND_RESTART = 0x18,
    SOUND_IS_PLAYING = 0x1c,
    SOUND_IS_LOOPING = 0x20,
    SOUND_SET_LOOPING = 0x24,
    SOUND_SET_PROGRESS = 0x2c,
    SOUND_GET_DURATION = 0x30,
    SOUND_SET_VOLUME = 0x34,
    SOUND_GET_VOLUME = 0x38,
    SOUND_LOAD = 0x44,
    SOUND_UNLOAD = 0x48,
    SOUND_RELOAD_IF_LOST = 0x4c,
};
