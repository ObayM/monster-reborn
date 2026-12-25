#include "../decomp.h"

/* one-time teardown of the global sound set */
GAME_FN(0x55ddc0, THISCALL, void, SoundSet_StaticDestruct, (uint32_t self)) {
    uint8_t done = GAME_VAR(uint8_t, 0xa536f0);

    if (done & 1)
        return;
    GAME_VAR(uint8_t, 0xa536f0) = done | 1;

    uint32_t scratch = ADDR(Sound_Set);

    uint32_t *head = (uint32_t *)Sound_SetHead;
    uint32_t first = *head;
    CALL(SoundSet_EraseRange, &Sound_Set, &scratch, first, head);

    head = (uint32_t *)Sound_SetHead;
    CALL(Mem_Free, head);
    Sound_SetHead = 0;
    Sound_SetCount = 0;

    CALL(CritSec_Enter, (uint32_t)&scratch);

    if (--Sound_SetNilUsers == 0) {
        CALL(Mem_Free, Sound_SetNil);
        Sound_SetNil = 0;
    }

    CALL_THIS(AT_CritSec_Leave, (uint32_t)&scratch);
}
