#include "../decomp.h"

/* masks a run of 24-bit entries (low 24 bits kept) for count = [a+0xc] * [b+8] */
GAME_FN(0x497310, THISCALL, uint32_t, Canvas_ClearAlpha, (uint32_t self)) {
    uint32_t *p = (uint32_t *)CALL(Canvas_GetPixels, self);
    uint32_t a = CALL(Canvas_GetBounds, self);
    uint32_t b = CALL(Canvas_GetBounds, self);
    uint32_t count = FIELD(uint32_t, (void *)a, 0xc) * FIELD(uint32_t, (void *)b, 0x8);

    while (count != 0) {
        *p = *p & 0x00ffffffu;
        p++;
        count--;
    }
    return 0;
}
