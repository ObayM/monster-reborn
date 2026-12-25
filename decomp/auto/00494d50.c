#include "../types/music_player.h"

/* Stores the flag and forwards it to the streaming Music object */
GAME_FN(0x494d50, THISCALL, uint32_t, MusicPlayer_SetLooping, (MusicPlayer *self, uint32_t value)) {
    self->looping = (uint8_t)value;
    void *music = self->music.ptr;
    VCALL(music, 0x44, value);
    return 0;
}
