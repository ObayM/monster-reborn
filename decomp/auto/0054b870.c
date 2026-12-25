#include "../decomp.h"

/* tail-calls virtual method at vtable slot 0x48 on the object at this+0x08, forwarding EDX and one stack argument */
GAME_FN(0x54b870, FASTCALL, uint32_t, MovieRef_GetDrawPos, (uint8_t *self, uint32_t edx_arg, uint32_t stack_arg)) {
    uint8_t *inner = (uint8_t *)FIELD(uint32_t, self, 0x08);
    uint8_t *vtbl = (uint8_t *)FIELD(uint32_t, inner, 0x00);
    uint32_t fn = FIELD(uint32_t, vtbl, 0x48);
    return CALL_FAST(fn, inner, edx_arg, stack_arg);
}
