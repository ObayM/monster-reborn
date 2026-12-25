#include "../decomp.h"

/* calls DashRect_DrawSide four times with different permutations of four dwords */
GAME_FN(0x477610, THISCALL, uint32_t, DashRect_DrawOutline, (void *self, uint32_t a, volatile uint32_t *p)) {
    CALL(DashRect_DrawSide, self, a, p[0], p[1], p[2], p[1], 0x270f);
    CALL(DashRect_DrawSide, self, a, p[2], p[1], p[2], p[3], 0x270f);
    CALL(DashRect_DrawSide, self, a, p[0], p[3], p[2], p[3], 0x270f);
    return CALL(DashRect_DrawSide, self, a, p[0], p[1], p[0], p[3], 0x270f);
}
