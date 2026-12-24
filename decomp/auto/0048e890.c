#include "../decomp.h"

/* releases the loaded module handle held by this object, if any */
GAME_FN(0x48e890, THISCALL, void, Module_Release_48e890, (uint8_t *self)) {
    uint32_t hmod = FIELD(uint32_t, self, 0x4);
    if (hmod != 0) {
        CALL_STD(GAME_VAR(uint32_t, 0x5da1cc), hmod);
        FIELD(uint32_t, self, 0x4) = 0;
    }
}
