#include "../decomp.h"

/* returns the id at global 0x5f3398+0x50 if any of the four slots is non-empty and the id differs from this+0xb4, else -1 */
GAME_FN(0x46e4c0, THISCALL, uint32_t, sub_46e4c0, (uint8_t *self)) {
    uint32_t loc[2];
    uint8_t *obj = FIELD(uint8_t *, self, 0xc);
    uint32_t *vt = FIELD(uint32_t *, obj, 0x248);
    CALL_THIS(vt[1], obj + 0x248, &loc[1], &loc[0]);
    uint8_t *g = GAME_VAR(uint8_t *, 0x5f3398);
    uint8_t *p = self + 0x5390;
    int i;
    for (i = 0; i < 4; i++, p += 0x10) {
        uint32_t a = FIELD(uint32_t, p, 0);
        if (a == 0) continue;
        if (((FIELD(uint32_t, p, 4) - a) & 0xfffffff0u) == 0) continue;
        if (g == 0) continue;
        if (FIELD(uint32_t, self, 0xb4) != FIELD(uint32_t, g, 0x50))
            return FIELD(uint32_t, g, 0x50);
    }
    return 0xffffffff;
}
