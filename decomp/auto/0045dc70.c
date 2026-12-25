#include "../decomp.h"

/* a node of the set's red-black tree; ObjectSet_Nil is the shared sentinel */
typedef struct ObjectSetNode {
    struct ObjectSetNode *left;
    struct ObjectSetNode *parent;
    struct ObjectSetNode *right;
    uint32_t key;
    uint32_t color;         /* 0 red, 1 black */
} ObjectSetNode;

/* frees every node of a subtree, recursing into the right child and then walking the left ones */
GAME_FN(0x45dc70, THISCALL, uint32_t, ObjectSet_DestroySubtree, (void *self, ObjectSetNode *node)) {
    uint32_t guard;
    CALL(CritSec_Enter, &guard);
    ObjectSetNode *cur = node;
    while (cur != (ObjectSetNode *)ObjectSet_Nil) {
        CALL(ObjectSet_DestroySubtree, self, cur->right);
        ObjectSetNode *next = cur->left;
        CALL(Mem_Free, cur);
        cur = next;
    }
    return CALL_THIS(AT_CritSec_Leave, &guard);
}
