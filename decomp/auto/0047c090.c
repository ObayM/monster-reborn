#include "../decomp.h"

/* destructor: resets the interface at 0x3c4, then the base class's */
GAME_FN(0x47c090, THISCALL, uint32_t, Destroy_47c090, (uint8_t *self))
{
    *(volatile uint32_t *)(self ? self + 0x3c4 : 0) = 0x5da8dc;
    guest_shift(4);   /* a jmp */
    return CALL_THIS(0x5632f0, self);
}
