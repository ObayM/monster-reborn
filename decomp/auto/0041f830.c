#include "../decomp.h"

/* moves on by 4, but waits at 0x80 until 0x18 is set; done at 0xc0 */
GAME_FN(0x41f830, THISCALL, int32_t, ChainMark_Step, (uint8_t *self))
{
    int32_t pos = FIELD(int32_t, self, 0x10);
    if (self[0x18] || pos < 0x80) pos += 4;
    FIELD(int32_t, self, 0x10) = pos;
    self[4] = pos < 0xc0;
    return pos;
}
