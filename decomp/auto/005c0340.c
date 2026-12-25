#include "../decomp.h"

/* Run every frame to carry on effect and music fades. */
GAME_FN(0x5c0340, CDECLCALL, uint8_t, Audio_UpdateFades, (void)) {
    if (!Audio_IsReady) return 0;
    CALL(Sfx_UpdateFades);
    CALL(Music_UpdateFade);
    return 1;
}
