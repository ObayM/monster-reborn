#include "../decomp.h"

/* tree iterator operator++ (in-order successor), with a lock object held on the stack */
GAME_FN(0x412a60, THISCALL, uint32_t, TreeIter_Next_412a60, (uint32_t *self)) {
    uint32_t lockA, lockB;
    uint32_t *node, *p, *nil;
    CALL(CritSec_Enter, &lockB);
    node = (uint32_t *)FIELD(uint32_t, (uint32_t *)*self, 8);
    nil = GAME_VAR(uint32_t *, 0x5f2fc0);
    if (node != nil) {
        CALL(CritSec_Enter, &lockA);
        while ((uint32_t *)node[0] != GAME_VAR(uint32_t *, 0x5f2fc0)) {
            node = (uint32_t *)node[0];
        }
        CALL_THIS(AT_sub_5c1ec9, &lockA);
        *self = (uint32_t)node;
    } else {
        uint32_t *par = (uint32_t *)FIELD(uint32_t, (uint32_t *)*self, 4);
        if (*self == FIELD(uint32_t, par, 8)) {
            do {
                *self = (uint32_t)par;
                par = (uint32_t *)FIELD(uint32_t, par, 4);
            } while (*self == FIELD(uint32_t, par, 8));
        }
        if (FIELD(uint32_t, (uint32_t *)*self, 8) != (uint32_t)par) {
            *self = (uint32_t)par;
        }
    }
    return CALL_THIS(AT_sub_5c1ec9, &lockB);
}
