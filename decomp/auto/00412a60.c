#include "../decomp.h"

/* tree iterator operator++ (in-order successor), with a lock object held on the stack */
GAME_FN(0x412a60, THISCALL, uint32_t, DwordMap_Next, (uint32_t *self)) {
    uint32_t outer_lock, inner_lock;
    uint32_t *node, *parent;

    CALL(CritSec_Enter, &outer_lock);
    node = (uint32_t *)FIELD(uint32_t, (uint32_t *)*self, 8);
    if (node != GAME_VAR(uint32_t *, ADDR(DwordMap_Nil))) {
        CALL(CritSec_Enter, &inner_lock);
        while (GAME_VAR(uint32_t *, ADDR(DwordMap_Nil)) != (uint32_t *)FIELD(uint32_t, node, 0))
            node = (uint32_t *)FIELD(uint32_t, node, 0);
        CALL_THIS(AT_CritSec_Leave, &inner_lock);
        *self = (uint32_t)node;
    } else {
        parent = (uint32_t *)FIELD(uint32_t, (uint32_t *)*self, 4);
        if (*self == FIELD(uint32_t, parent, 8)) {
            do {
                *self = (uint32_t)parent;
                parent = (uint32_t *)FIELD(uint32_t, parent, 4);
            } while (*self == FIELD(uint32_t, parent, 8));
        }
        if (FIELD(uint32_t, (uint32_t *)*self, 8) != (uint32_t)parent)
            *self = (uint32_t)parent;
    }
    return CALL_THIS(AT_CritSec_Leave, &outer_lock);
}
