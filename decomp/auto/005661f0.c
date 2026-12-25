#include "../decomp.h"

typedef struct RbNode RbNode;
struct RbNode {
    RbNode *left;    /* 0x00 */
    RbNode *parent;  /* 0x04 */
    RbNode *right;   /* 0x08 */
    uint32_t key;    /* 0x0c */
    uint32_t color;  /* 0x10  0 = red, 1 = black */
};
_Static_assert(offsetof(RbNode, parent) == 4 && offsetof(RbNode, right) == 8
               && offsetof(RbNode, key) == 0xc && offsetof(RbNode, color) == 0x10, "RbNode");

/* first node whose key is greater than the given one */
GAME_FN(0x5661f0, THISCALL, uint32_t *, TimerSet_UpperBound, (uint8_t *self, uint32_t *key)) {
    uint32_t guard;
    CALL(CritSec_Enter, &guard);
    RbNode *best = FIELD(RbNode *, self, 4);
    RbNode *node = best->parent;
    RbNode *nil = GAME_VAR(RbNode *, ADDR(TimerSet_Nil));
    while (node != nil) {
        if (*key < node->key) {
            best = node;
            node = node->left;
        } else {
            node = node->right;
        }
    }
    CALL_THIS(AT_CritSec_Leave, &guard);
    return (uint32_t *)best;
}
