#include "../decomp.h"

/* one-time teardown of a global tree/cache object */
GAME_FN(0x55ddc0, THISCALL, void, sub_55ddc0, (uint32_t self)) {
    uint32_t node;
    uint8_t *slot;
    uint32_t p, first, cnt, q;
    uint8_t cl = GAME_VAR(uint8_t, 0xa536f0);

    if ((cl & 1u) != 0)
        return;
    GAME_VAR(uint8_t, 0xa536f0) = (uint8_t)(cl | 1u);

    slot = (uint8_t *)&node;
    *(uint32_t *)slot = 0xa536f8u;

    p = GAME_VAR(uint32_t, 0xa536fc);
    first = *(uint32_t *)p;
    CALL(Tree_EraseRange_55f140, 0xa536f8u, (uint32_t)slot, first, p);

    p = GAME_VAR(uint32_t, 0xa536fc);
    CALL(sub_54a2d0, p);
    GAME_VAR(uint32_t, 0xa536fc) = 0;
    GAME_VAR(uint32_t, 0xa53704) = 0;

    CALL(CritSec_Enter, (uint32_t)slot);

    cnt = GAME_VAR(uint32_t, 0xa5370c);
    cnt = cnt - 1u;
    GAME_VAR(uint32_t, 0xa5370c) = cnt;
    if (cnt == 0) {
        q = GAME_VAR(uint32_t, 0xa53708);
        CALL(sub_54a2d0, q);
        GAME_VAR(uint32_t, 0xa53708) = 0;
    }

    CALL_THIS(AT_sub_5c1ec9, (uint32_t)slot);
}
