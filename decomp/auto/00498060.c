#include "../decomp.h"

/* queries obj via its virtual method, then dispatches to one of two self virtual methods based on the result */
GAME_FN(0x498060, FASTCALL, uint32_t, Canvas_DrawFaded, (uint32_t self, uint32_t edx_in, uint32_t obj, uint32_t arg2, uint32_t arg3, uint32_t mode, uint32_t arg5, uint32_t arg6, uint32_t arg7)) {
    uint32_t s;
    uint32_t ret;
    uint32_t self_vtbl;
    uint32_t other;

    if (mode == 0) {
        return 0;
    }

    if (mode == 0x100) {
        return CALL_THIS(*(uint32_t *)(*(uint32_t *)self + 0x88), self,
                         obj, arg2, arg3, arg5, arg6, arg7);
    }

    s = (mode << 8) | mode;
    s = (s << 8) | mode;

    ret = CALL_FAST(*(uint32_t *)(*(uint32_t *)obj + 0x40), obj, edx_in);
    self_vtbl = *(uint32_t *)self;

    other = 0x00ffffffu - s;

    if ((ret & 0xff) == 0) {
        return CALL_THIS(*(uint32_t *)(self_vtbl + 0x14), self,
                         obj, arg2, arg3, other, s, arg5, arg6, arg7);
    }

    return CALL_THIS(*(uint32_t *)(self_vtbl + 0x34), self,
                     obj, arg2, arg3, other, s, arg5, arg6, arg7);
}
