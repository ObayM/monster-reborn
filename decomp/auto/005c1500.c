#include "../decomp.h"

/* returns nonzero if *handle is set and both sub-checks succeed; return value keeps the original upper EAX bits */
GAME_FN(0x5c1500, CDECLCALL, uint32_t, Music_FadeOutSlot, (uint32_t *handle, uint32_t target)) {
    if (*handle == 0) {
        return (uint32_t)handle & 0xffffff00u;
    }

    uint32_t r = CALL(Music_IsSlotValid, handle);
    if ((r & 0xff) == 0) {
        return r;
    }

    r = CALL(Music_StartFade, target);
    return (r & 0xffffff00u) | ((r & 0xff) != 0);
}
