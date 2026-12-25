#include "../decomp.h"

/* computes a 32-byte-stride entry pointer and a fixed offset from two fields of this */
GAME_FN(0x442a10, THISCALL, uint32_t *, AttributeDialog_GetSlotPos, (uint32_t *self, uint32_t *out, uint32_t index)) {
    uint32_t a = (index - 3) << 5;
    a += self[7];   /* [this + 0x1c] */
    uint32_t b = self[8] - 0x10;   /* [this + 0x20] */
    out[0] = a;
    out[1] = b;
    return out;
}
