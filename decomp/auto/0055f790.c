#include "../decomp.h"

/* recursively frees all nodes of a tree (RB-tree style, sentinel at Sound_SetNil) */
GAME_FN(0x55f790, THISCALL, uint32_t, SoundSet_EraseSubtree, (void *self, uint32_t *node)) {
    uint32_t tmp = 0;
    uint32_t *next;
    CALL(CritSec_Enter, &tmp);
    if (node != GAME_VAR(uint32_t *, ADDR(Sound_SetNil))) {
        do {
            CALL(SoundSet_EraseSubtree, self, node[2]);
            next = (uint32_t *)node[0];
            CALL(Mem_Free, node);
            node = next;
        } while (node != GAME_VAR(uint32_t *, ADDR(Sound_SetNil)));
    }
    return CALL_THIS(AT_CritSec_Leave, &tmp);
}
