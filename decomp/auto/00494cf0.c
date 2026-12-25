#include "../types/music_player.h"

/* Reports the playing flag, pulling the stream back into place when it has drifted just past its end */
GAME_FN(0x494cf0, THISCALL, uint32_t, MusicPlayer_IsPlaying, (MusicPlayer *self)) {
    uint32_t looping = VCALL(self, MUSICPLAYER_IS_LOOPING);
    uint32_t playing = self->playing;

    if ((looping & 0xffu) != 0) {
        return (looping & 0xffffff00u) | playing;
    }
    if (playing == 0) {
        return looping & 0xffffff00u;
    }

    guest_shift(-4);   /* edi is only saved from here on */
    int32_t duration = (int32_t)VCALL(self, MUSICPLAYER_GET_DURATION);
    void *music = self->music.ptr;
    int32_t position = (int32_t)VCALL(music, 0x24);
    int32_t diff = duration - position;
    uint32_t result = (uint32_t)position;

    if (diff >= -100 && diff <= 100) {
        VCALL(self, MUSICPLAYER_STOP);
        music = self->music.ptr;
        result = VCALL(music, 0x3c, duration);
    }
    return (result & 0xffffff00u) | self->playing;
}
