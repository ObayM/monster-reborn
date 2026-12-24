#include "../decomp.h"

/* tree node erase (std::map-style recursive _Erase), with a lock guard object around it */
GAME_FN(0x413660, THISCALL, uint32_t, Tree_Erase_413660, (void *self, uint32_t *node)) {
    uint32_t guard;
    uint32_t *cur;
    uint32_t *next;
    CALL_THIS(0x5c1e2d, &guard);
    cur = node;
    if (cur != GAME_VAR(uint32_t *, 0x5f2fc0)) {
        do {
            CALL_THIS(0x413660, self, cur[2]);
            next = (uint32_t *)cur[0];
            CALL_CDECL(0x54a2d0, cur);
            cur = next;
        } while (cur != GAME_VAR(uint32_t *, 0x5f2fc0));
    }
    return CALL_THIS(0x5c1ec9, &guard);
}
