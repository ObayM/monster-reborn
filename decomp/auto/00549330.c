#include "../decomp.h"

/* sets this object's vtable and removes it from the current thread objects' lists */
GAME_FN(0x549330, THISCALL, uint32_t, Obj_Init_549330, (uint32_t *self)) {
    uint32_t obj;

    *self = 0x5dc9e0u;

    obj = CALL_CDECL(0x494470);
    if (obj != 0) {
        CALL_THIS(0x5493f0, (uint32_t *)(obj + 0x1d4), (uint32_t)self);
    }

    obj = CALL_CDECL(0x494620);
    if (obj != 0) {
        CALL_THIS(0x5493f0, (uint32_t *)(obj + 0x54), (uint32_t)self);
    }

    return CALL_THIS(0x549050, self);
}
