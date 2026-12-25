#include "../decomp.h"

/* advances a counter at +0x10 by 0x10, initializing it via an error/log call if unset, and flags whether the result is <= 0x180 */
GAME_FN(0x450a90, THISCALL, uint32_t, ShowCardEffect_Update, (void *self)) {
    if (FIELD(uint32_t, self, 0x10) == 0) {
        CALL(Sound_Play, 0x1000000d, 0);
    }
    uint32_t nv = FIELD(uint32_t, self, 0x10) + 0x10;
    FIELD(uint32_t, self, 0x10) = nv;
    uint8_t flag = ((int32_t)nv <= 0x180) ? 1 : 0;
    FIELD(uint8_t, self, 0x04) = flag;
    return (nv & 0xffffff00u) | flag;
}
