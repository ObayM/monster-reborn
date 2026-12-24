#include "../decomp.h"

/* initializes an object: sets its vtable pointer and clears a global flag, optionally freeing it */
GAME_FN(0x44cce0, THISCALL, uint32_t *, sub_44cce0, (uint32_t *self, uint32_t flag)) {
    uint8_t al = (uint8_t)flag;
    self[0] = 0x5db234;
    GAME_VAR(uint32_t, 0x5f3400) = 0;
    if ((al & 1) != 0) {
        CALL_CDECL(0x54a2d0, (uint32_t)self);
    }
    return self;
}
