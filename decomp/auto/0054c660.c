#include "../decomp.h"

/* decrements a reference/activity counter; on reaching zero, if the owner is inactive,
   invokes teardown virtuals and releases the associated interface object */
GAME_FN(0x54c660, THISCALL, uint32_t, Movie_Pause, (uint8_t *self)) {
    uint32_t count;
    uint32_t obj;
    uint32_t arg1;
    uint32_t arg2;
    uint32_t *vtbl;

    if (FIELD(uint32_t, self, 0x1ac) == 0) {
        return 0xffffffff;
    }
    count = FIELD(uint32_t, self, 0x170);
    if (count == 0) {
        return 0;
    }
    count--;
    FIELD(uint32_t, self, 0x170) = count;
    if (count != 0) {
        return 0;
    }

    vtbl = *(uint32_t **)self;
    if ((uint8_t)CALL_THIS(vtbl[0x1c / 4], self) != 0) {
        return 0;
    }

    obj = FIELD(uint32_t, self, 0x1ac);
    arg1 = FIELD(uint32_t, self, 0x198);
    arg2 = FIELD(uint32_t, self, 0x19c);

    vtbl = *(uint32_t **)self;
    CALL_THIS(vtbl[0x14 / 4], self);

    obj = FIELD(uint32_t, self, 0x1ac);
    CALL_STD((*(uint32_t **)obj)[0x28 / 4], obj, arg1, arg2);

    obj = FIELD(uint32_t, self, 0x1ac);
    CALL_STD((*(uint32_t **)obj)[0x1c / 4], obj, 1);

    FIELD(uint32_t, self, 0x170) = 0;
    return 0;
}
