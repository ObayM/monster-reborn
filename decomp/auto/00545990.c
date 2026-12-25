#include "../decomp.h"

/* guarded one-time teardown of a global refcounted container and its lock */
GAME_FN(0x545990, CDECLCALL, void, SpareTree_StaticDestruct, (void)) {
    uint8_t flags = GAME_VAR(uint8_t, 0x5f6dd0);
    if (flags & 1) return;
    GAME_VAR(uint8_t, 0x5f6dd0) = flags | 1;

    uint32_t slot = ADDR(SpareTree_Global);
    uint32_t items = GAME_VAR(uint32_t, 0x5f6ddc);
    uint32_t first = *(uint32_t *)(uintptr_t)items;
    CALL(SpareTree_EraseRange, (uint32_t *)ADDR(SpareTree_Global), &slot, first, items);

    CALL(Mem_Free, GAME_VAR(uint32_t, 0x5f6ddc));
    GAME_VAR(uint32_t, 0x5f6ddc) = 0;
    GAME_VAR(uint32_t, 0x5f6de4) = 0;

    CALL(CritSec_Enter, (uint32_t)(uintptr_t)&slot);

    SpareTree_NilUsers--;
    if (SpareTree_NilUsers == 0) {
        CALL(Mem_Free, SpareTree_Nil);
        SpareTree_Nil = 0;
    }

    CALL_THIS(AT_CritSec_Leave, (uint32_t)(uintptr_t)&slot);
}
