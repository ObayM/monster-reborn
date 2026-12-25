#include "../types/music_player.h"

GAME_FN(0x494c00, THISCALL, uint8_t, MusicPlayer_IsPaused, (MusicPlayer *self)) {
    return self->paused;
}
