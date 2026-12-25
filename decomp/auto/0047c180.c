#include "../decomp.h"

/* calls a virtual method on the object at offset 0x3d4, then marks state 1 at 0x44e */
GAME_FN(0x47c180, THISCALL, uint32_t, JapaneseTextBox_CreateSurface, (uint8_t *self, uint32_t arg1, uint32_t arg2)) {
    uint32_t *vtable = *(uint32_t **)(self + 0x3d4);
    uint32_t r = CALL_THIS(vtable[0x68 / 4], self + 0x3d4, arg1, arg2, 0);
    *(uint8_t *)(self + 0x44e) = 1;
    return r;
}
