#include "../types/music_player.h"

/* resumes a paused player: refuses while it is playing or not paused, then rewinds the Music object and clears the pause state */
GAME_FN(0x494a60, FASTCALL, uint32_t, MusicPlayer_Resume, (MusicPlayer *self, uint32_t arg)) {
    uint32_t *vtbl = (uint32_t *)self->vtbl;
    if ((uint8_t)CALL_FAST(vtbl[MUSICPLAYER_IS_PLAYING / 4], self, arg) != 0) {
        return 99;
    }
    if ((uint8_t)VCALL(self, MUSICPLAYER_IS_PAUSED) == 0) {
        return 99;
    }

    void **music_vtbl = *(void ***)self->music.ptr;
    CALL_THIS(music_vtbl[2], self->music.ptr, 0);

    music_vtbl = *(void ***)self->music.ptr;
    CALL_THIS(music_vtbl[0xf], self->music.ptr, self->paused_at);

    music_vtbl = *(void ***)self->music.ptr;
    self->playing = (uint8_t)CALL_THIS(music_vtbl[1], self->music.ptr);

    music_vtbl = *(void ***)self->music.ptr;
    CALL_THIS(music_vtbl[8], self->music.ptr, self->volume);

    uint8_t playing = self->playing;
    self->paused = 0;
    self->paused_at = 0;
    return playing == 0;
}
