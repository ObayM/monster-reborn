#include "../decomp.h"

/* calls DrawLine_4773d0 four times with different permutations of four dwords */
GAME_FN(0x477610, THISCALL, uint32_t, sub_477610, (void *self, uint32_t a, volatile uint32_t *p)) {
    CALL(DrawLine_4773d0, self, a, p[0], p[1], p[2], p[1], 0x270f);
    CALL(DrawLine_4773d0, self, a, p[2], p[1], p[2], p[3], 0x270f);
    CALL(DrawLine_4773d0, self, a, p[0], p[3], p[2], p[3], 0x270f);
    return CALL(DrawLine_4773d0, self, a, p[0], p[1], p[0], p[3], 0x270f);
}
