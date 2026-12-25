#include "../decomp.h"

/* forwards to a virtual method at vtable offset 0x7c with seven arguments */
GAME_FN(0x41add0, THISCALL, uint32_t, Surface_DrawPlain,
        (uint32_t *self, uint32_t a1, uint32_t a2, uint32_t a3,
         uint32_t a4, uint32_t a5, uint32_t a6, uint32_t a7)) {
    return CALL_THIS(((uint32_t *)*self)[0x1f], self, a1, a2, a3, a4, a5, a6, a7);
}
