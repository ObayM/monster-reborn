#include "../decomp.h"

/* Takes the fade length in frames. */
GAME_FN(0x5c0430, CDECLCALL, uint8_t, Audio_FadeOutEffects, (uint32_t arg)) {
    if (Audio_IsReady == 0) {
        return 0;
    }
    CALL(Music_FadeOutEffectGroup, &arg);
    CALL(Sfx_FadeOutEffectGroup, &arg);
    return 1;
}
