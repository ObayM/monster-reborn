#include "../decomp.h"

/* erases a whole subtree of the map, depth first, under the map's lock */
GAME_FN(0x413660, THISCALL, uint32_t, DwordMap_DeleteSubtree, (void *self, uint32_t *node)) {
    uint32_t guard;
    uint32_t *cur = node;
    CALL(CritSec_Enter, &guard);
    if (cur != (uint32_t *)DwordMap_Nil) {
        do {
            CALL(DwordMap_DeleteSubtree, self, cur[2]);
            uint32_t *next = (uint32_t *)cur[0];
            CALL(Mem_Free, cur);
            cur = next;
        } while (cur != (uint32_t *)DwordMap_Nil);
    }
    return CALL_THIS(AT_CritSec_Leave, &guard);
}
