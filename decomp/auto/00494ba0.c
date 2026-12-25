#include "../decomp.h"

/* checks virtual state flags, toggles two members, and reports success */
GAME_FN(0x494ba0, THISCALL, uint32_t, MusicPlayer_Pause, (uint8_t *self)) {
    uint32_t *vt;
    uint32_t child;
    uint32_t *childVt;
    uint32_t tmp;
    uint8_t result;

    vt = (uint32_t *)FIELD(uint32_t, self, 0);
    if ((CALL_THIS(vt[7], self) & 0xff) == 0) {
        return 99;
    }

    vt = (uint32_t *)FIELD(uint32_t, self, 0);
    if ((CALL_THIS(vt[17], self) & 0xff) != 0) {
        return 99;
    }

    child = FIELD(uint32_t, self, 8);
    childVt = (uint32_t *)FIELD(uint32_t, child, 0);
    tmp = CALL_THIS(childVt[9], child);
    FIELD(uint32_t, self, 0x38) = tmp;

    child = FIELD(uint32_t, self, 8);
    childVt = (uint32_t *)FIELD(uint32_t, child, 0);
    result = (uint8_t)CALL_THIS(childVt[2], child, 0);

    child = FIELD(uint32_t, self, 8);
    childVt = (uint32_t *)FIELD(uint32_t, child, 0);
    tmp = FIELD(uint32_t, self, 0x38);
    CALL_THIS(childVt[15], child, tmp);

    FIELD(uint8_t, self, 0x34) = 0;
    FIELD(uint8_t, self, 0x35) = 1;
    return result == 0;
}
