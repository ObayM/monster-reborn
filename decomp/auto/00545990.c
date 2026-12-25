#include "../decomp.h"

/* guarded one-time teardown of a global refcounted container and its lock */
GAME_FN(0x545990, CDECLCALL, void, SpareTree_StaticDestruct, (void)) {
    uint8_t flags = SpareTree_Initialized;
    if (flags & 1) return;
    SpareTree_Initialized = flags | 1;

    uint32_t slot = ADDR(SpareTree_Global);
    uint32_t items = SpareTree_Nodes;
    uint32_t first = *(uint32_t *)(uintptr_t)items;
    CALL(SpareTree_EraseRange, (uint32_t *)ADDR(SpareTree_Global), &slot, first, items);

    CALL(Mem_Free, SpareTree_Nodes);
    SpareTree_Nodes = 0;
    SpareTree_NodeCount = 0;

    CALL(CritSec_Enter, (uint32_t)(uintptr_t)&slot);

    SpareTree_NilUsers--;
    if (SpareTree_NilUsers == 0) {
        CALL(Mem_Free, SpareTree_Nil);
        SpareTree_Nil = 0;
    }

    CALL_THIS(AT_CritSec_Leave, (uint32_t)(uintptr_t)&slot);
}
