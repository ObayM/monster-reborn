#include "../decomp.h"

/* One node of the balanced tree behind TimerSet, as far as the iterator needs it */
typedef struct TimerNode {
    uint32_t left;
    uint32_t parent;
    uint32_t right;
} TimerNode;

/* Steps the iterator in *self on to the in-order successor of the node it holds */
GAME_FN(0x566030, THISCALL, uint32_t, TimerSet_Next, (uint32_t *self)) {
    uint32_t guard1, guard2;
    uint32_t nil;
    TimerNode *node, *next, *parent;

    CALL(CritSec_Enter, &guard1);
    node = (TimerNode *)*self;
    nil = TimerSet_Nil;
    next = (TimerNode *)node->right;
    if ((uint32_t)next != nil) {
        CALL(CritSec_Enter, &guard2);
        nil = TimerSet_Nil;
        while ((uint32_t)next->left != nil) {
            next = (TimerNode *)next->left;
        }
        CALL_THIS(AT_CritSec_Leave, &guard2);
        *self = (uint32_t)next;
    } else {
        parent = (TimerNode *)node->parent;
        while (*self == (uint32_t)parent->right) {
            *self = (uint32_t)parent;
            parent = (TimerNode *)parent->parent;
        }
        if (((TimerNode *)*self)->right != (uint32_t)parent) {
            *self = (uint32_t)parent;
        }
    }
    return CALL_THIS(AT_CritSec_Leave, &guard1);
}
