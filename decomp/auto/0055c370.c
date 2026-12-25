#include "../decomp.h"

/* moves a value towards its end by 0x10 each frame, or by 1 every few frames if that is negative */
GAME_FN(0x55c370, THISCALL, void, Slide_Update, (uint8_t *self))
{
    int32_t step = FIELD(int32_t, self, 0x10), down = self[0x1b], end = FIELD(int32_t, self, down ? 8 : 0xc);
    if (step <= 0) { if (++FIELD(int32_t, self, 0x14) != -step) return; FIELD(int32_t, self, 0x14) = 0; step = 1; }
    int32_t pos = FIELD(int32_t, self, 4) + (down ? -step : step);
    int32_t done = down ? pos <= end : pos >= end;
    FIELD(int32_t, self, 4) = done ? end : pos;
    self[0x18] = done;
}
