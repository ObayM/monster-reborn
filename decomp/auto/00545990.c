#include "../decomp.h"

/* guarded one-time teardown of a global refcounted container and its lock */
GAME_FN(0x545990, CDECLCALL, void, SpareTree_StaticDestruct, (void)) {
    uint8_t flags = GAME_VAR(uint8_t, 0x5f6dd0);
    if (flags & 1) {
        return;
    }
    GAME_VAR(uint8_t, 0x5f6dd0) = (uint8_t)(flags | 1);

    uint32_t slot = ADDR(SpareTree_Global);
    uint32_t p = GAME_VAR(uint32_t, 0x5f6ddc);
    uint32_t first = *(uint32_t *)(uintptr_t)p;

    CALL(SpareTree_EraseRange, (uint32_t *)0x5f6dd8, &slot, first, p);

    uint32_t p2 = GAME_VAR(uint32_t, 0x5f6ddc);
    CALL(Mem_Free, p2);

    GAME_VAR(uint32_t, 0x5f6ddc) = 0;
    GAME_VAR(uint32_t, 0x5f6de4) = 0;

    CALL(CritSec_Enter, (uint32_t)(uintptr_t)&slot);

    int32_t refs = SpareTree_NilUsers - 1;
    SpareTree_NilUsers = refs;
    if (refs == 0) {
        uint32_t q = SpareTree_Nil;
        CALL(Mem_Free, q);
        SpareTree_Nil = 0;
    }

    CALL_THIS(AT_CritSec_Leave, (uint32_t)(uintptr_t)&slot);
}
