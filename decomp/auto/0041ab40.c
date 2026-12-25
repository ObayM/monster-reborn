#include "../decomp.h"

/* Uses the source's own alpha if it has any, the color key if not. */
GAME_FN(0x41ab40, THISCALL, uint32_t, Surface_DrawAuto,
        (uint32_t *self, uint32_t *arg1, uint32_t arg2, uint32_t arg3,
         uint32_t arg4, uint32_t arg5, uint32_t arg6)) {
    uint32_t result = CALL_THIS(((uint32_t *)*arg1)[0x10], arg1);
    uint32_t *vtbl = (uint32_t *)*self;
    if ((uint8_t)result == 0)
        return CALL_THIS(vtbl[2], self, arg1, arg2, arg3, arg4, arg5, arg6);
    return CALL_THIS(vtbl[10], self, arg1, arg2, arg3, arg4, arg5, arg6);
}
