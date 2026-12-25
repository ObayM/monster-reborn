#include "../decomp.h"

/* recursively frees a tree of nodes (next at +0, child subtree at +8) until the sentinel at ObjectSet_Nil */
GAME_FN(0x45dc70, THISCALL, uint32_t, ObjectSet_DestroySubtree, (void *self, uint32_t *node)) {
    uint32_t guard;
    uint32_t *cur;
    uint32_t *next;

    CALL(CritSec_Enter, &guard);
    cur = node;
    if (cur != GAME_VAR(uint32_t *, ADDR(ObjectSet_Nil))) {
        do {
            CALL(ObjectSet_DestroySubtree, self, cur[2]);
            next = (uint32_t *)cur[0];
            CALL(Mem_Free, cur);
            cur = next;
        } while (next != GAME_VAR(uint32_t *, ADDR(ObjectSet_Nil)));
    }
    return CALL_THIS(AT_CritSec_Leave, &guard);
}
