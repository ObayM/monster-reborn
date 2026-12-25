#include "../types/music.h"

/* Checks the global stream object and, in group 1, a second condition; returns false only if Music_StartFade fails. */
GAME_FN(0x5c1530, CDECLCALL, uint32_t, Music_FadeOutEffectGroup, (uint32_t target)) {
    StreamBuffer *stream = (StreamBuffer *)Music_Stream;
    if (stream == 0) {
        return 1;
    }

    uint32_t state = VCALL(stream, STREAMBUFFER_SILENCE);
    if ((uint8_t)state != 0 && Music_Group == 1) {
        uint32_t r = CALL(Music_StartFade, target);
        if ((uint8_t)r == 0) {
            return r;
        }
        return (r & 0xffffff00u) | 1u;
    }
    return (state & 0xffffff00u) | 1u;
}
