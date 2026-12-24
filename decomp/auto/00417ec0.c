#include "../decomp.h"

/* initializes a node, calling a virtual reset and allocating a 0x80-byte object for it; returns the object */
GAME_FN(0x417ec0, THISCALL, uint32_t, sub_417ec0, (uint32_t *self)) {
    uint32_t *vtbl = (uint32_t *)(*self);
    uint32_t obj;

    CALL_THIS(vtbl[1], self);

    obj = CALL_CDECL(0x54a1d0, 0x80);
    if (obj != 0) {
        obj = CALL_THIS(0x4a9cc0, (void *)obj);
    } else {
        obj = 0;
    }

    self[1] = obj;
    self[3] = (uint32_t)self;
    self[2] = (uint32_t)self;
    return obj;
}
