#include "../decomp.h"

/* recursively frees a tree of nodes (next at +0, child subtree at +8) until the sentinel at 0x5f3338 */
GAME_FN(0x45dc70, THISCALL, uint32_t, Tree_Erase_45dc70, (void *self, uint32_t *node)) {
    uint32_t guard;
    uint32_t *cur;
    uint32_t *next;

    CALL_THIS(0x5c1e2d, &guard);
    cur = node;
    if (cur != GAME_VAR(uint32_t *, 0x5f3338)) {
        do {
            CALL_THIS(0x45dc70, self, cur[2]);
            next = (uint32_t *)cur[0];
            CALL_CDECL(0x54a2d0, cur);
            cur = next;
        } while (next != GAME_VAR(uint32_t *, 0x5f3338));
    }
    return CALL_THIS(0x5c1ec9, &guard);
}
