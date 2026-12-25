#include "../decomp.h"

/* constructor: sets vtable Buffer_Vtable, clears fields 8/0xc/0x10, then calls ByteBuffer_BeginWrite on this */
GAME_FN(0x40f950, THISCALL, uint32_t *, Buffer_Construct, (uint32_t *self)) {
    volatile uint8_t local_11 = 0;
    *(uint8_t *)(self + 1) = local_11;
    self[2] = 0;
    self[3] = 0;
    self[4] = 0;
    self[0] = ADDR(Buffer_Vtable);
    CALL(ByteBuffer_BeginWrite, self);
    return self;
}
