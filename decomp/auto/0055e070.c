#include "../decomp.h"

/* tail-dispatches the virtual method at vtable offset 0x48, forwarding ECX, EDX and the stack argument */
GAME_FN(0x55e070, FASTCALL, uint32_t, TailVirtualDispatch_55e070, (uint32_t *self, uint32_t edx_arg, uint32_t stack_arg)) {
    uint32_t vtbl = self[0];
    uint32_t fn = ((uint32_t *)vtbl)[0x48 / 4];
    return CALL_FAST(fn, self, edx_arg, stack_arg);
}
