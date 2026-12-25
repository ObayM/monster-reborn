#include "../types/music_player.h"

/* While paused the position saved at pausing time is reported, otherwise the Music object is asked */
GAME_FN(0x494d70, THISCALL, uint32_t, MusicPlayer_GetPosition, (MusicPlayer *self)) {
    if ((uint8_t)VCALL(self, MUSICPLAYER_IS_PLAYING) != 0) {
        void *music = self->music.ptr;
        return VCALL(music, 0x24);
    }
    if ((uint8_t)VCALL(self, MUSICPLAYER_IS_PAUSED) != 0) {
        return self->paused_at;
    }
    void *music = self->music.ptr;
    return VCALL(music, 0x40);
}
