#include "../decomp.h"

/* constructor: sets vtable 0x5da600, clears fields 8/0xc/0x10, then calls 0x55d890 on this */
GAME_FN(0x40f950, THISCALL, uint32_t *, sub_40f950_40f950, (uint32_t *self)) {
    volatile uint8_t local_11 = 0;
    *(uint8_t *)(self + 1) = local_11;
    self[2] = 0;
    self[3] = 0;
    self[4] = 0;
    self[0] = 0x5da600;
    CALL_THIS(0x55d890, self);
    return self;
}
