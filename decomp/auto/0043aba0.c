#include "../decomp.h"

/* computes a position (x, y) from the given index and writes it to out */
GAME_FN(0x43aba0, THISCALL, int32_t *, DuelList_GetSlotPos, (uint8_t *self, int32_t *out, int32_t index))
{
    uint32_t arr = FIELD(uint32_t, self, 0x48);
    uint8_t idx = FIELD(uint8_t, self, 0x1fc);
    int32_t v30 = (int32_t)FIELD(uint32_t, self, 0x30);
    int32_t iVar2 = (int32_t)FIELD(uint32_t, (uint8_t *)arr, 4 + idx * 8);

    int32_t sign = (v30 < 0) ? -1 : 0;
    uint32_t adjusted = (uint32_t)(v30 - sign);
    int32_t half = (int32_t)((adjusted >> 1) | (adjusted & 0x80000000u));

    int32_t y = iVar2 - half + (int32_t)FIELD(uint32_t, self, 0x20);
    int32_t x = (int32_t)((((uint32_t)index - 2u) << 6) + FIELD(uint32_t, self, 0x1c));

    out[0] = x;
    out[1] = y;
    return out;
}
