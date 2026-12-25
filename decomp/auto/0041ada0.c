#include "../decomp.h"

/* forwards seven arguments to the virtual method at vtable offset 0x78 */
GAME_FN(0x41ada0, THISCALL, uint32_t, Surface_DrawKeyed, (void *self, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6, uint32_t a7)) {
    uint32_t fn = *(uint32_t *)(*(uint32_t *)self + 0x78);
    return CALL_THIS(fn, self, a1, a2, a3, a4, a5, a6, a7);
}
