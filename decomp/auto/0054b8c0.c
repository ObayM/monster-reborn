#include "../decomp.h"

/* thunk: forwards to virtual method vtable[0x50] of the object at self+8 */
GAME_FN(0x54b8c0, THISCALL, uint32_t, MovieRef_GetFrameSurface, (uint8_t *self, uint32_t arg)) {
    uint8_t *inner = (uint8_t *)FIELD(uint32_t, self, 8);
    uint32_t vtbl = FIELD(uint32_t, inner, 0);
    return CALL_THIS(FIELD(uint32_t, (uint8_t *)vtbl, 0x50), inner, arg);
}
