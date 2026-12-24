#include "../decomp.h"

/* next value on the way from the start at 4 to the end at 8 */
GAME_FN(0x5476f0, THISCALL, int32_t, NextFrame_5476f0, (int32_t *self))
{
    int32_t total = self[3], n = self[4];
    if (n >= total) return self[0] = self[2];
    self[4] = ++n;
    return self[0] = (int32_t)((uint32_t)(self[2] - self[1]) * n) / total + self[1];
}
