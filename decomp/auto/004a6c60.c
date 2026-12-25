#include "../decomp.h"

/* releases the two COM-style objects held at +8 and +4, after calling a cdecl cleanup */
GAME_FN(0x4a6c60, THISCALL, uint32_t, DirectSound_Release, (uint32_t *self)) {
    uint32_t *p;
    CALL(Sound_StopAll);
    p = (uint32_t *)self[2];
    if (p) {
        CALL_STD(((uint32_t *)p[0])[2], p);
        self[2] = 0;
    }
    p = (uint32_t *)self[1];
    if (p) {
        CALL_STD(((uint32_t *)p[0])[6], p, self[4], 1);
    }
    p = (uint32_t *)self[1];
    if (p) {
        CALL_STD(((uint32_t *)p[0])[2], p);
        self[1] = 0;
    }
    return 0;
}
