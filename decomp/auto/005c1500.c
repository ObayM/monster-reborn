#include "../decomp.h"

/* returns nonzero if *p is set and both sub-checks succeed; return value keeps the original upper EAX bits */
GAME_FN(0x5c1500, CDECLCALL, uint32_t, Music_FadeOutSlot, (uint32_t *p, uint32_t arg)) {
    uint32_t r;
    if (*p == 0) {
        return (uint32_t)p & 0xFFFFFF00u;
    }
    r = CALL(Music_IsSlotValid, p);
    if ((r & 0xFF) == 0) {
        return r;
    }
    r = CALL(Music_StartFade, arg);
    return (r & 0xFFFFFF00u) | ((r & 0xFF) != 0);
}
