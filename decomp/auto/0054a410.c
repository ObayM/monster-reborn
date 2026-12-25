#include "../decomp.h"

/* one-shot teardown of the global tree and its associated resources */
GAME_FN(0x54a410, CDECLCALL, void, PoolTree_StaticDestruct, (void)) {
    uint8_t flags = PoolTree_StaticGuard;
    if (flags & 1) {
        return;
    }
    PoolTree_StaticGuard = flags | 1;

    uint32_t node = ADDR(PoolTree_Object);
    uint32_t *range = (uint32_t *)GAME_VAR(uint32_t, 0xa52e74);
    CALL(PoolTree_EraseRange, ADDR(PoolTree_Object), &node, *range, (uint32_t)range);

    CALL(Mem_Free, GAME_VAR(uint32_t, 0xa52e74));
    GAME_VAR(uint32_t, 0xa52e74) = 0;
    GAME_VAR(uint32_t, 0xa52e7c) = 0;
    CALL(CritSec_Enter, (uint32_t)&node);

    if (--PoolTree_NilUsers == 0) {
        CALL(Mem_Free, PoolTree_Nil);
        PoolTree_Nil = 0;
    }
    CALL(CritSec_Leave);
}
