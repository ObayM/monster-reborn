#include "../decomp.h"

/* releases the loaded module handle held by this object, if any */
GAME_FN(0x48e890, THISCALL, void, Module_Release, (uint8_t *self)) {
    uint32_t hmod = FIELD(uint32_t, self, 0x4);
    if (hmod != 0) {
        WIN32(FreeLibrary, hmod);
        FIELD(uint32_t, self, 0x4) = 0;
    }
}
