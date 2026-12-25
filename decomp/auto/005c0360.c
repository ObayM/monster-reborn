#include "../decomp.h"

/* False silences the music without stopping it. */
GAME_FN(0x5c0360, CDECLCALL, uint32_t, Music_SetAudible, (uint32_t arg)) {
    uint32_t v;
    if (Audio_IsReady == 0) {
        return 0;
    }
    v = (uint32_t)(-(int32_t)((arg & 0xff) != 0)) & 0x7f;
    CALL(Music_SetAudibleVolume, &v);
    return 1;
}
