#include "../decomp.h"

/* constructor: initializes a list-like object (vtable ObjectList_Vtable, three zeroed fields) and registers it via DwordMap_InsertUnique */
GAME_FN(0x40fbb0, THISCALL, uint32_t *, ObjectList_Construct, (uint32_t *self)) {
    uint8_t junk = 0;
    uint32_t loc[2];
    uint32_t buf[2];

    *(uint8_t *)(self + 1) = junk;
    self[2] = 0;
    self[3] = 0;
    self[4] = 0;
    loc[1] = (uint32_t)self;
    *self = ADDR(ObjectList_Vtable);
    loc[0] = (uint32_t)self;
    CALL(DwordMap_InsertUnique, 0x5f3328, buf, loc);
    return self;
}
