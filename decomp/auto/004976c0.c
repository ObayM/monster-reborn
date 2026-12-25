#include "../decomp.h"

/* bounds-check (x,y) against the rect at 0xc..0x18; on success store pixel color (24 bits) at 0x50 and return 0, else 1 */
GAME_FN(0x4976c0, THISCALL, uint32_t, Canvas_SetKeyFromPixel, (void *self, int32_t x, int32_t y)) {
    if (x < FIELD(int32_t, self, 0xc)) return 1;
    if (x >= FIELD(int32_t, self, 0x14)) return 1;
    if (y < FIELD(int32_t, self, 0x10)) return 1;
    if (y >= FIELD(int32_t, self, 0x18)) return 1;
    uint32_t c = CALL(Canvas_GetPixel, self, x, y);
    FIELD(uint32_t, self, 0x50) = c & 0xffffff;
    return 0;
}
