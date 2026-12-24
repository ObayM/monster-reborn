#include "../decomp.h"

/* forwards six arguments to virtual method at vtable offset 0x8c */
GAME_FN(0x41ae00, THISCALL, uint32_t, Object_ForwardCall_41ae00,
        (void *self, uint32_t a1, uint32_t a2, uint32_t a3,
         uint32_t a4, uint32_t a5, uint32_t a6)) {
    uint32_t fn = *(uint32_t *)(*(uint32_t *)self + 0x8c);
    return CALL_THIS(fn, self, a1, a2, a3, a4, a5, a6);
}
