#include "../decomp.h"

/* destructor: tears down sub-objects at self+0x5c and self+0x4c, then a refcounted buffer at self+0x38 */
GAME_FN(0x43f2a0, THISCALL, uint32_t, sub_43f2a0_43f2a0, (uint8_t *self)) {
    CALL_THIS(0x402850, self + 0xd8, 1);
    *(uint32_t *)(self + 0x5c) = 0x5da4b0;
    CALL_THIS(GAME_VAR(uint32_t, 0x5da4c4), self + 0x5c, 0x7fffffff);
    {
        uint32_t last = *(uint32_t *)(self + 0xc0);
        uint32_t first = *(uint32_t *)(self + 0xbc);
        CALL_THIS(0x413950, self + 0xb8, first, last);
    }
    CALL_THIS(0x41cd70, self + 0xb8);
    CALL_THIS(0x549630, self + 0x5c);
    *(uint32_t *)(self + 0x4c) = 0x5da9f0;
    CALL_THIS(0x443050, self + 0x4c);
    *(uint32_t *)(self + 0x4c) = 0x5da448;
    *(uint32_t *)(self + 0x48) = 0x5da8dc;
    {
        uint32_t p = *(uint32_t *)(self + 0x38);
        if (p != 0) {
            uint8_t *q = (uint8_t *)(p - 1);
            uint8_t ref = *q;
            if (ref == 0 || ref == 0xff) {
                CALL_CDECL(0x54a2d0, q);
            } else {
                *q = (uint8_t)(ref - 1);
            }
        }
    }
    *(uint32_t *)(self + 0x38) = 0;
    *(uint32_t *)(self + 0x3c) = 0;
    *(uint32_t *)(self + 0x40) = 0;
    *(uint32_t *)(self + 0x0) = 0x5dac44;
    return CALL_THIS(0x45cfe0, self);
}
