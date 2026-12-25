#include "../decomp.h"

/* one-time teardown of a global tree/cache object */
GAME_FN(0x55ddc0, THISCALL, void, SoundSet_StaticDestruct, (uint32_t self)) {
    uint32_t node;
    uint8_t *slot;
    uint32_t p, first, cnt, q;
    uint8_t cl = GAME_VAR(uint8_t, 0xa536f0);

    if ((cl & 1u) != 0)
        return;
    GAME_VAR(uint8_t, 0xa536f0) = (uint8_t)(cl | 1u);

    slot = (uint8_t *)&node;
    *(uint32_t *)slot = ADDR(Sound_Set);

    p = Sound_SetHead;
    first = *(uint32_t *)p;
    CALL(SoundSet_EraseRange, 0xa536f8u, (uint32_t)slot, first, p);

    p = Sound_SetHead;
    CALL(Mem_Free, p);
    Sound_SetHead = 0;
    Sound_SetCount = 0;

    CALL(CritSec_Enter, (uint32_t)slot);

    cnt = Sound_SetNilUsers;
    cnt = cnt - 1u;
    Sound_SetNilUsers = cnt;
    if (cnt == 0) {
        q = Sound_SetNil;
        CALL(Mem_Free, q);
        Sound_SetNil = 0;
    }

    CALL_THIS(AT_CritSec_Leave, (uint32_t)slot);
}
