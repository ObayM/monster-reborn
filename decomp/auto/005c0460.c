#include "../decomp.h"

/* Takes the fade length in frames. */
GAME_FN(0x5c0460, CDECLCALL, uint8_t, Audio_FadeOutMusic, (uint32_t frames)) {
    if (Audio_IsReady == 0) {
        return 0;
    }
    CALL(Music_FadeOutMusicGroup, &frames);
    CALL(Sfx_FadeOutMusicGroup, &frames);
    return 1;
}
