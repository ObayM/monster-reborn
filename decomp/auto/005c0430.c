#include "../decomp.h"

/* Takes the fade length in frames. */
GAME_FN(0x5c0430, CDECLCALL, uint8_t, Audio_FadeOutEffects, (uint32_t frames)) {
    if (Audio_IsReady == 0) {
        return 0;
    }
    CALL(Music_FadeOutEffectGroup, &frames);
    CALL(Sfx_FadeOutEffectGroup, &frames);
    return 1;
}
