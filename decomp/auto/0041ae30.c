#include "../decomp.h"

/* forwards four arguments plus three zeroes to the object's virtual method at vtable offset 0x90 */
GAME_FN(0x41ae30, THISCALL, uint32_t, Surface_DrawAlpha, (void *self, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4)) {
    uint32_t *vtbl = *(uint32_t **)self;
    return CALL_THIS(vtbl[0x24], self, a1, a2, a3, a4, 0, 0, 0);
}
