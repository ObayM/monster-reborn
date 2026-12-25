#include "../decomp.h"

/* Milliseconds, -1 when the handle is not an effect. */
GAME_FN(0x5c04e0, CDECLCALL, uint32_t, Audio_GetEffectLength, (uint32_t param)) {
    if (Audio_IsReady == 0) {
        return 0xffffffffu;
    }
    if ((param & 0xf0000000u) != 0x10000000u) {
        return 0xffffffffu;
    }
    return CALL(Sfx_GetLength, &param);
}
