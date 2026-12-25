#include "../types/music.h"

/* returns 0 only when the global stream object is active, group is 2, and the check at Music_StartFade fails */
GAME_FN(0x5c1570, CDECLCALL, uint32_t, Music_FadeOutMusicGroup, (uint32_t target)) {
    StreamBuffer *stream = (StreamBuffer *)Music_Stream;
    if (stream != 0) {
        uint32_t state = VCALL(stream, STREAMBUFFER_SILENCE);
        if ((state & 0xff) != 0 && Music_Group == 2) {
            state = CALL(Music_StartFade, target);
            if ((state & 0xff) == 0) {
                return state;
            }
        }
    }
    return 1;
}
