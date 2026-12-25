#include "../decomp.h"

/* Takes the fade length in frames. */
GAME_FN(0x5c0460, CDECLCALL, uint8_t, Audio_FadeOutMusic, (uint32_t first)) {
    if (Audio_IsReady == 0) {
        return 0;
    }
    CALL(Music_FadeOutMusicGroup, &first);
    CALL(Sfx_FadeOutMusicGroup, &first);
    return 1;
}
