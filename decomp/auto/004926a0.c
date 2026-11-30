#include "../decomp.h"

/* calls vtable[3] on the sub-object at this-0x34, frees the buffer at this-0x3c, returns true */
GAME_FN(0x4926a0, THISCALL, uint32_t, sub_4926a0_4926a0, (uint8_t *self)) {
    uint32_t eax;
    uint8_t *sub = self - 0x34;
    uint32_t vt = FIELD(uint32_t, sub, 0);
    CALL_THIS(FIELD(uint32_t, (uint8_t *)vt, 0xc), sub);
    eax = FIELD(uint32_t, self, -0x3c);
    if (eax != 0) {
        eax = CALL_CDECL(0x5c50aa, eax);
        FIELD(uint32_t, self, -0x3c) = 0;
    }
    return (eax & 0xffffff00u) | 1;
}
