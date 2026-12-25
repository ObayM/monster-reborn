#include "../decomp.h"

/* tree node erase (std::map-style recursive _Erase), with a lock guard object around it */
GAME_FN(0x413660, THISCALL, uint32_t, DwordMap_DeleteSubtree, (void *self, uint32_t *node)) {
    uint32_t guard;
    uint32_t *cur;
    uint32_t *next;
    CALL(CritSec_Enter, &guard);
    cur = node;
    if (cur != GAME_VAR(uint32_t *, ADDR(DwordMap_Nil))) {
        do {
            CALL(DwordMap_DeleteSubtree, self, cur[2]);
            next = (uint32_t *)cur[0];
            CALL(Mem_Free, cur);
            cur = next;
        } while (cur != GAME_VAR(uint32_t *, ADDR(DwordMap_Nil)));
    }
    return CALL_THIS(AT_CritSec_Leave, &guard);
}
