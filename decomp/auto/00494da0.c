#include "../types/music_player.h"

/* the extra 0 args stand in for the saved ebx the original pushes before its later calls */
GAME_FN(0x494da0, THISCALL, uint32_t, MusicPlayer_SetPosition, (MusicPlayer *self, int32_t value)) {
    int32_t duration = (int32_t)VCALL(self, MUSICPLAYER_GET_DURATION);
    if (value > duration) {
        value = (int32_t)VCALL(self, MUSICPLAYER_GET_DURATION);
    }
    if (value < 0) {
        value = 0;
    }
    if ((uint8_t)VCALL(self, MUSICPLAYER_IS_PAUSED) != 0) {
        self->paused_at = value;
        return 0;
    }
    uint8_t was_playing = (uint8_t)VCALL(self, MUSICPLAYER_IS_PLAYING, 0);
    VCALL(self, MUSICPLAYER_STOP, 0);
    void *music = self->music.ptr;
    VCALL(music, 0x3c, value, 0);
    if (was_playing != 0) {
        return VCALL(self, MUSICPLAYER_PLAY);
    }
    return 0;
}
