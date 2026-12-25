#include "../decomp.h"

/* guarded one-time teardown of a global refcounted container and its lock */
GAME_FN(0x545990, CDECLCALL, void, GlobalCleanup_545990, (void)) {
    uint8_t flags = GAME_VAR(uint8_t, 0x5f6dd0);
    if (flags & 1) {
        return;
    }
    GAME_VAR(uint8_t, 0x5f6dd0) = (uint8_t)(flags | 1);

    uint32_t slot = 0x5f6dd8;
    uint32_t p = GAME_VAR(uint32_t, 0x5f6ddc);
    uint32_t first = *(uint32_t *)(uintptr_t)p;

    CALL(Tree_EraseRange_545af0, (uint32_t *)0x5f6dd8, &slot, first, p);

    uint32_t p2 = GAME_VAR(uint32_t, 0x5f6ddc);
    CALL(sub_54a2d0, p2);

    GAME_VAR(uint32_t, 0x5f6ddc) = 0;
    GAME_VAR(uint32_t, 0x5f6de4) = 0;

    CALL(CritSec_Enter, (uint32_t)(uintptr_t)&slot);

    int32_t refs = GAME_VAR(int32_t, 0x5f6dec) - 1;
    GAME_VAR(int32_t, 0x5f6dec) = refs;
    if (refs == 0) {
        uint32_t q = GAME_VAR(uint32_t, 0x5f6de8);
        CALL(sub_54a2d0, q);
        GAME_VAR(uint32_t, 0x5f6de8) = 0;
    }

    CALL_THIS(AT_sub_5c1ec9, (uint32_t)(uintptr_t)&slot);
}
