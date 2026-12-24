#include "../decomp.h"

/* destructor/finalizer: resets vtable, frees the owned pointer (0x4), clears the flag (0x8) */
GAME_FN(0x549d80, THISCALL, void, sub_549d80, (uint8_t *self)) {
    uint32_t p = FIELD(uint32_t, self, 0x4);
    FIELD(uint32_t, self, 0x0) = 0x5dca4c;
    if (p != 0 && FIELD(uint8_t, self, 0x8) != 0) {
        CALL_CDECL(0x54a2d0, p);
        FIELD(uint8_t, self, 0x8) = 0;
    }
    FIELD(uint32_t, self, 0x4) = 0;
}
