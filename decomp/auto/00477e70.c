#include "../decomp.h"

/* releases the held resource if owned, then clears the pointer */
GAME_FN(0x477e70, THISCALL, void, AutoArray_Free, (uint8_t *self)) {
    uint32_t buffer = FIELD(uint32_t, self, 4);
    if (buffer != 0 && FIELD(uint8_t, self, 8) != 0) {
        CALL(Mem_Free, buffer);
        FIELD(uint8_t, self, 8) = 0;
    }
    FIELD(uint32_t, self, 4) = 0;
}
