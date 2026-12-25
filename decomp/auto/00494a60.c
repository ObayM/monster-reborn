#include "../types/music.h"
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

    VCALL(self->music.ptr, MUSIC_STOP, 0);
    VCALL(self->music.ptr, MUSIC_SET_START_MS, self->paused_at);
    self->playing = (uint8_t)VCALL(self->music.ptr, MUSIC_PLAY);
    VCALL(self->music.ptr, MUSIC_SET_VOLUME, self->volume);

    uint8_t playing = self->playing;
    self->paused = 0;
    self->paused_at = 0;
    return playing == 0;
}
