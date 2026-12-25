#include "../decomp.h"

/* constructor: initializes a list-like object (vtable 0x5da604, three zeroed fields) and registers it via Map_InsertUnique_4128e0 */
GAME_FN(0x40fbb0, THISCALL, uint32_t *, sub_40fbb0, (uint32_t *self)) {
    uint8_t junk = 0;
    uint32_t loc[2];
    uint32_t buf[2];

    *(uint8_t *)(self + 1) = junk;
    self[2] = 0;
    self[3] = 0;
    self[4] = 0;
    loc[1] = (uint32_t)self;
    *self = 0x5da604;
    loc[0] = (uint32_t)self;
    CALL(Map_InsertUnique_4128e0, 0x5f3328, buf, loc);
    return self;
}
