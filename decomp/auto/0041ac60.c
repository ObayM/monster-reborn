#include "../decomp.h"

/* forwards a seven-argument call to virtual method slot 0x90 of this */
GAME_FN(0x41ac60, THISCALL, uint32_t, Surface_DrawMixed,
        (void *self, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4,
         uint32_t a5, uint32_t a6, uint32_t a7)) {
    uint32_t *vtbl = *(uint32_t **)self;
    return CALL_THIS(vtbl[0x90 / 4], self, a1, a2, a3, a4, a5, a6, a7);
}
