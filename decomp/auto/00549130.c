#include "../decomp.h"

/* initializes an object, removes it from per-thread lists, and initializes its vtable */
GAME_FN(0x549130, THISCALL, uint32_t, Obj_Init_549130, (uint32_t *self)) {
    uint32_t obj;

    *(uint32_t *)self = 0x5dc9b8u;

    obj = CALL_CDECL(0x494470);
    if (obj != 0) {
        CALL_THIS(0x5493f0, (uint32_t *)(obj + 0x1bc), (uint32_t)self);
    }

    obj = CALL_CDECL(0x494620);
    if (obj != 0) {
        CALL_THIS(0x5493f0, (uint32_t *)(obj + 0x3c), (uint32_t)self);
    }

    return CALL_THIS(0x549050, self);
}
