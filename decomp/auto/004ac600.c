#include "../decomp.h"

/* one node of the registry's tree (node: left 0, parent 4, right 8) */
typedef struct TreeNode {
    struct TreeNode *left;    /* 0x00 */
    struct TreeNode *parent;  /* 0x04 */
    struct TreeNode *right;   /* 0x08 */
} TreeNode;

/* the tree's shared empty node */
#define REGISTRY_NIL GAME_VAR(TreeNode *, ADDR(Surface_RegistryNil))

/* red-black tree iterator operator++ (std::set/map style) */
GAME_FN(0x4ac600, THISCALL, uint32_t, SurfaceSet_IterNext, (TreeNode **iterator)) {
    uint32_t outer_lock = 0, inner_lock = 0;
    TreeNode *node, *next;
    CALL(CritSec_Enter, &outer_lock);
    node = *iterator;
    next = node->right;
    if (next == REGISTRY_NIL) {
        TreeNode *parent = node->parent;
        if (*iterator == parent->right) {
            *iterator = parent;
            parent = parent->parent;
            while (*iterator == parent->right) {
                *iterator = parent;
                parent = parent->parent;
            }
        }
        if ((*iterator)->right != parent) {
            *iterator = parent;
        }
    } else {
        TreeNode *left;
        CALL(CritSec_Enter, &inner_lock);
        left = next->left;
        if (left != REGISTRY_NIL) {
            do {
                next = left;
                left = next->left;
            } while (left != REGISTRY_NIL);
        }
        CALL_THIS(AT_CritSec_Leave, &inner_lock);
        *iterator = next;
    }
    return CALL_THIS(AT_CritSec_Leave, &outer_lock);
}
