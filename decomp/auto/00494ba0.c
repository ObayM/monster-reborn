#include "../types/music_player.h"

/* pauses playback, remembering the position */
GAME_FN(0x494ba0, THISCALL, uint32_t, MusicPlayer_Pause, (MusicPlayer *self)) {
    if ((uint8_t)VCALL(self, MUSICPLAYER_IS_PLAYING) == 0) {
        return 99;
    }
    if ((uint8_t)VCALL(self, MUSICPLAYER_IS_PAUSED) != 0) {
        return 99;
    }

    void **music_vtbl = *(void ***)self->music.ptr;
    self->paused_at = CALL_THIS(music_vtbl[9], self->music.ptr);

    music_vtbl = *(void ***)self->music.ptr;
    uint8_t result = (uint8_t)CALL_THIS(music_vtbl[2], self->music.ptr, 0);

    music_vtbl = *(void ***)self->music.ptr;
    CALL_THIS(music_vtbl[15], self->music.ptr, self->paused_at);

    self->playing = 0;
    self->paused = 1;
    return result == 0;
}
