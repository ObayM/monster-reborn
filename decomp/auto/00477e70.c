#include "../decomp.h"

/* releases the held resource if owned, then clears the pointer */
GAME_FN(0x477e70, THISCALL, void, Resource_Release, (uint8_t *self)) {
    if (FIELD(uint32_t, self, 4) != 0 && FIELD(uint8_t, self, 8) != 0) {
        CALL(sub_54a2d0, FIELD(uint32_t, self, 4));
        FIELD(uint8_t, self, 8) = 0;
    }
    FIELD(uint32_t, self, 4) = 0;
}
