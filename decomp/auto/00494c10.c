#include "../types/music_player.h"

/* Fades the streaming Music down over 25 timer ticks, sends it to silence, restores the volume,
 * clears the playing and paused flags and returns the probe result's low byte */
GAME_FN(0x494c10, THISCALL, uint32_t, MusicPlayer_FadeOutAndStop, (MusicPlayer *self)) {
    uint32_t *timer = (uint32_t *)&ORIG_STACK(uint32_t, 0x10);
    uint32_t start_volume = VCALL(self, MUSICPLAYER_GET_VOLUME);
    uint32_t fade_step = (uint32_t)((int32_t)(start_volume + 10000u) / 25);

    CALL(Timer_Construct, timer);
    CALL(Timer_Reset, timer);
    for (uint32_t elapsed = 0; (int32_t)elapsed < 25; elapsed = CALL(Timer_GetElapsed, timer)) {
        void *music = self->music.ptr;
        VCALL(music, 0x20, start_volume - elapsed * fade_step);
    }
    void *music = self->music.ptr;
    VCALL(music, 0x20, -10000);
    music = self->music.ptr;
    uint32_t result = VCALL(music, 0x08, 0) & 0xffu;
    music = self->music.ptr;
    VCALL(music, 0x20, start_volume);
    self->playing = 0;
    self->paused = 0;
    music = self->music.ptr;
    VCALL(music, 0x3c, 0);
    CALL(Timer_Destroy, timer);
    return result;
}
