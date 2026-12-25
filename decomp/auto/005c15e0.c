#include "../types/music.h"

/* returns nonzero if the object referenced by *handle is in a usable/active state */
GAME_FN(0x5c15e0, CDECLCALL, uint32_t, Music_IsStopped, (uint32_t *handle)) {
    uint32_t r = CALL(Music_GetIndex, handle);
    if ((int32_t)r < 0) {
        return r & 0xffffff00u;
    }

    uint32_t track = *handle;
    if (Music_Queued == track) {
        return track & 0xffffff00u;
    }

    if ((uint32_t)Music_Current == track) {
        StreamBuffer *stream = (StreamBuffer *)Music_Stream;
        if (stream != 0) {
            uint32_t state = VCALL(stream, STREAMBUFFER_SILENCE);
            if ((state & 0xff) != 0) {
                return state & 0xffffff00u;
            }
            return (state & 0xffffff00u) | 1u;
        }
    }
    return (track & 0xffffff00u) | 1u;
}
