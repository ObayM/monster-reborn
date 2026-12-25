#include "../types/music_player.h"

/* asks the Music object for its current volume */
GAME_FN(0x494e30, THISCALL, uint32_t, MusicPlayer_GetVolume, (MusicPlayer *self)) {
    return VCALL(self->music.ptr, 0x1c);
}
