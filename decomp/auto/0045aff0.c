#include "../decomp.h"

/* forwards eight arguments to the virtual method at vtable offset 0x34 of the object stored at self+8 */
GAME_FN(0x45aff0, THISCALL, uint32_t, Object_Forward8_45aff0,
        (uint8_t *self, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4,
         uint32_t a5, uint32_t a6, uint32_t a7, uint32_t a8)) {
    uint8_t *inner = FIELD(uint8_t *, self, 8);
    void **vtbl = *(void ***)inner;
    return CALL_THIS(FIELD(uint32_t, vtbl, 0x34), inner, a1, a2, a3, a4, a5, a6, a7, a8);
}
