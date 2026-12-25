#include "../decomp.h"

/* clears the four fields from 0x10 on */
GAME_FN(0x48fc30, THISCALL, uint32_t, StreamBuffer_ClearState, (uint8_t *self))
{
    FIELD(uint32_t, self, 0x10) = 0;
    FIELD(uint32_t, self, 0x14) = 0;
    FIELD(uint32_t, self, 0x18) = 0;
    FIELD(uint32_t, self, 0x1c) = 0;
    return 1;
}
