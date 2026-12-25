#include "../pixels.h"

/* frees a whole subtree: the child links first, then the flat list of nodes */
GAME_FN(0x565ca0, THISCALL, uint32_t, TimerSet_FreeSubtree, (void *self, uint32_t *node)) {
    uint32_t lock;
    CALL(CritSec_Enter, &lock);
    if (node != GAME_VAR(uint32_t *, ADDR(TimerSet_Nil))) {
        uint32_t *cur = node;
        do {
            CALL(TimerSet_FreeSubtree, self, cur[2]);
            uint32_t *next = (uint32_t *)cur[0];
            CALL(Mem_Free, cur);
            cur = next;
        } while (cur != GAME_VAR(uint32_t *, ADDR(TimerSet_Nil)));
    }
    return CALL_THIS(AT_CritSec_Leave, &lock);
}
