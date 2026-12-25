#include "../decomp.h"

/* recursively frees all nodes of a tree (RB-tree style, sentinel at 0xa53708) */
GAME_FN(0x55f790, THISCALL, uint32_t, Tree_EraseSubtree, (void *self, uint32_t *node)) {
    uint32_t tmp = 0;
    uint32_t *next;
    CALL(CritSec_Enter, &tmp);
    if (node != GAME_VAR(uint32_t *, 0xa53708)) {
        do {
            CALL(Tree_EraseSubtree, self, node[2]);
            next = (uint32_t *)node[0];
            CALL(sub_54a2d0, node);
            node = next;
        } while (node != GAME_VAR(uint32_t *, 0xa53708));
    }
    return CALL_THIS(AT_sub_5c1ec9, &tmp);
}
