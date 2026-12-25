#include "../decomp.h"

/* stores a mode field and forwards a call to a sub-object, computing a shift amount from a table indexed by [this+0x10] */
GAME_FN(0x40e1f0, THISCALL, uint32_t, AffectMarks_Draw,
        (uint8_t *self, uint8_t *param2, const uint32_t *param3, int32_t param4))
{
    uint32_t idx;
    int32_t t, prod;
    uint32_t fn;

    if (FIELD(uint32_t, self, 0x128) != (uint32_t)param4) {
        FIELD(uint32_t, self, 0x128) = (uint32_t)param4;
        CALL(AffectMarks_DrawStrips, self, param4);
    }

    idx = (FIELD(uint32_t, self, 0x10) - 0x80u) & 0x1ffu;
    t = *(int32_t *)(ADDR(Math_Cosines) + idx * 4u);
    t >>= 8;
    prod = (int32_t)((uint32_t)t * 7u);
    if (prod < 0) {
        prod += 7;
    }
    prod >>= 3;

    fn = *(uint32_t *)(*(uint32_t *)param2 + 0x50);
    return CALL_THIS(fn, param2, (uint32_t)(uintptr_t)(self + 0xa4),
                     param3[0], param3[1], 0u, (uint32_t)prod);
}
