#include "../decomp.h"

/* an empty vector; the allocator byte is what happened to be on the stack */
GAME_FN(0x463d30, THISCALL, uint8_t *, TypeAhead_Construct, (uint8_t *self))
{
    self[4] = (uint32_t)self >> 24;
    FIELD(uint32_t, self, 8) = 0;
    FIELD(uint32_t, self, 0xc) = 0;
    FIELD(uint32_t, self, 0x10) = 0;
    return self;
}
