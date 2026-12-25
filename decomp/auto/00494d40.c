#include "../types/music_player.h"

GAME_FN(0x494d40, THISCALL, uint8_t, MusicPlayer_IsLooping, (MusicPlayer *self)) {
    return self->looping;
}
