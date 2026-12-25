#include "../decomp.h"

GAME_FN(0x565ca0, THISCALL, uint32_t, TimerSet_FreeSubtree, (void *self, uint32_t *node)) {
    uint32_t lockit;
    CALL(CritSec_Enter, &lockit);
    if (node != GAME_VAR(uint32_t *, TimerSet_Nil)) {
        uint32_t *cur = node;
        uint32_t *next;
        do {
            CALL(TimerSet_FreeSubtree, self, cur[2]);
            next = (uint32_t *)cur[0];
            CALL(sub_54a2d0, cur);
            cur = next;
        } while (cur != GAME_VAR(uint32_t *, TimerSet_Nil));
    }
    return CALL_THIS(AT_sub_5c1ec9, &lockit);
}
