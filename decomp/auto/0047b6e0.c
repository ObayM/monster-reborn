#include "../decomp.h"

/* calls a virtual method on the object at offset 0x3cc, then marks state 1 at 0x446 */
GAME_FN(0x47b6e0, THISCALL, uint32_t, TextBox_CreateSurface, (uint8_t *self, uint32_t arg1, uint32_t arg2)) {
    uint32_t *vtable = *(uint32_t **)(self + 0x3cc);
    uint32_t r = CALL_THIS(vtable[0x68 / 4], self + 0x3cc, arg1, arg2, 0);
    *(uint8_t *)(self + 0x446) = 1;
    return r;
}
