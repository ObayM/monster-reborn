#include "../decomp.h"

/* allocates a 4-byte node holding a value and passes it to the method on the member at +0xdc */
GAME_FN(0x4615d0, THISCALL, void, sub_4615d0_4615d0, (uint32_t self, uint32_t value)) {
    uint32_t *node = (uint32_t *)CALL_CDECL(0x54a1d0, 4);
    if (node) {
        *node = value;
        CALL_THIS(0x477810, self + 0xdc, (uint32_t)node);
        return;
    }
    CALL_THIS(0x477810, self + 0xdc, 0);
}
