#include "../decomp.h"

/* advances a counter, validates the object, and notifies a sub-object */
GAME_FN(0x54c6e0, THISCALL, int32_t, Movie_Play, (void *self)) {
    int32_t value;
    uint32_t delta;
    uint32_t *vtable;
    uint32_t *obj;

    if (FIELD(uint32_t, self, 0x1ac) == 0) {
        return -1;
    }

    value = (int32_t)FIELD(uint32_t, self, 0x170);
    if (value > 0) {
        delta = 1;
    } else {
        delta = (uint32_t)(((value >= 0) ? 1 : 0) - 1);
    }
    FIELD(uint32_t, self, 0x170) += delta;

    vtable = *(uint32_t **)self;
    if ((uint8_t)CALL_THIS(vtable[7], self) == 0) {
        return -1;
    }

    FIELD(uint32_t, self, 0x170) = 1;

    obj = (uint32_t *)FIELD(uint32_t, self, 0x1ac);
    vtable = *(uint32_t **)obj;
    CALL_STD(vtable[8], obj, (uint8_t *)self + 0x198);

    obj = (uint32_t *)FIELD(uint32_t, self, 0x1ac);
    vtable = *(uint32_t **)obj;
    CALL_STD(vtable[7], obj, 0);

    return 0;
}
