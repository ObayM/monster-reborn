#include "../decomp.h"

/* one-shot cleanup of a global container and reference-counted allocation */
GAME_FN(0x4a9c30, THISCALL, void, sub_4a9c30, (uint32_t self)) {
    uint8_t flag;
    uint32_t *slot;
    uint32_t p;
    uint32_t first;

    flag = GAME_VAR(uint8_t, 0x5f6d70);
    if (flag & 1) return;
    GAME_VAR(uint8_t, 0x5f6d70) = (uint8_t)(flag | 1);

    slot = (uint32_t *)((uint8_t *)guest_frame() - 4);
    *slot = 0x005f6d78u;

    p = GAME_VAR(uint32_t, 0x5f6d7c);
    first = *(uint32_t *)p;
    CALL(Tree_EraseRange_4ac4d0, (void *)0x005f6d78, slot, first, p);

    p = GAME_VAR(uint32_t, 0x5f6d7c);
    CALL(sub_54a2d0, p);

    GAME_VAR(uint32_t, 0x5f6d7c) = 0;
    GAME_VAR(uint32_t, 0x5f6d84) = 0;

    CALL(CritSec_Enter, slot);

    {
        uint32_t count = GAME_VAR(uint32_t, 0x5f6d8c) - 1;
        GAME_VAR(uint32_t, 0x5f6d8c) = count;
        if (count == 0) {
            uint32_t q = GAME_VAR(uint32_t, 0x5f6d88);
            CALL(sub_54a2d0, q);
            GAME_VAR(uint32_t, 0x5f6d88) = 0;
        }
    }

    CALL_THIS(AT_sub_5c1ec9, slot);
}
