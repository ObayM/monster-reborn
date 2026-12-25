#include "../decomp.h"

/* Steps the iterator in *self on to the in-order successor of the node it holds */
GAME_FN(0x566030, THISCALL, uint32_t, TimerSet_Next, (uint32_t *self)) {
    uint32_t guard1, guard2;
    uint32_t nil;
    uint32_t node, next, parent;

    CALL(CritSec_Enter, &guard1);
    node = *self;
    nil = TimerSet_Nil;
    next = FIELD(uint32_t, node, 8);
    if (next != nil) {
        CALL(CritSec_Enter, &guard2);
        nil = TimerSet_Nil;
        while (FIELD(uint32_t, next, 0) != nil) {
            next = FIELD(uint32_t, next, 0);
        }
        CALL_THIS(AT_CritSec_Leave, &guard2);
        *self = next;
    } else {
        parent = FIELD(uint32_t, node, 4);
        while (*self == FIELD(uint32_t, parent, 8)) {
            *self = parent;
            parent = FIELD(uint32_t, parent, 4);
        }
        if (FIELD(uint32_t, *self, 8) != parent) {
            *self = parent;
        }
    }
    return CALL_THIS(AT_CritSec_Leave, &guard1);
}
