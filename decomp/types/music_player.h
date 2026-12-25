/* The game's music: one streaming Music object plus pause, loop and volume state (vtable MusicPlayer_Vtable) */
#pragma once
#include "image_list.h"

typedef struct MusicPlayer {
    uint32_t vtbl;              /* 0x00 */
    OwnedPtr music;             /* 0x04  the Music that streams */
    SharedRef factory;          /* 0x0c  makes file readers */
    String name;                /* 0x1c  of the open file */
    uint8_t looping;            /* 0x2c */
    uint8_t unknown_2d[7];      /* 0x2d */
    uint8_t playing;            /* 0x34 */
    uint8_t paused;             /* 0x35 */
    uint32_t paused_at;         /* 0x38  ms */
    int32_t volume;             /* 0x3c  -10000 is silent */
    SharedRef data;             /* 0x40 */
} MusicPlayer;
_Static_assert(sizeof(MusicPlayer) == 0x50, "MusicPlayer");
_Static_assert(offsetof(MusicPlayer, name) == 0x1c, "MusicPlayer.name");
_Static_assert(offsetof(MusicPlayer, playing) == 0x34, "MusicPlayer.playing");

enum {
    MUSICPLAYER_OPEN = 0x04,
    MUSICPLAYER_CLOSE = 0x08,
    MUSICPLAYER_PLAY = 0x0c,
    MUSICPLAYER_RESUME = 0x10,
    MUSICPLAYER_STOP = 0x14,
    MUSICPLAYER_PAUSE = 0x18,
    MUSICPLAYER_IS_PLAYING = 0x1c,
    MUSICPLAYER_IS_LOOPING = 0x20,
    MUSICPLAYER_SET_LOOPING = 0x24,
    MUSICPLAYER_GET_POSITION = 0x28,
    MUSICPLAYER_SET_POSITION = 0x2c,
    MUSICPLAYER_GET_DURATION = 0x30,
    MUSICPLAYER_SET_VOLUME = 0x34,
    MUSICPLAYER_GET_VOLUME = 0x38,
    MUSICPLAYER_IS_PAUSED = 0x44,
    MUSICPLAYER_SET_FACTORY = 0x48,
    MUSICPLAYER_GET_FACTORY = 0x4c,
};
