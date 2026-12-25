#include "../types/std.h"

/* node of the map's red-black tree: left, parent, right at 0/4/8 */

/* std::map/set iterator operator++ (in-order successor) */
GAME_FN(0x55fb20, THISCALL, uint32_t, SoundSetIterator_Increment, (TreeNode **it)) {
    uint32_t guard, inner_guard;
    CALL(CritSec_Enter, &guard);
    TreeNode *node = *it;
    TreeNode *nil = (TreeNode *)Sound_SetNil;
    TreeNode *right = node->right;
    if (right == nil) {
        TreeNode *parent = node->parent;
        if (*it == parent->right) {
            do {
                *it = parent;
                parent = parent->parent;
            } while (*it == parent->right);
        }
        if ((*it)->right != parent) {
            *it = parent;
        }
    } else {
        CALL(CritSec_Enter, &inner_guard);
        nil = (TreeNode *)Sound_SetNil;
        TreeNode *walk = right;
        TreeNode *child = walk->left;
        while (child != nil) {
            walk = child;
            child = walk->left;
        }
        CALL_THIS(AT_CritSec_Leave, &inner_guard);
        *it = walk;
    }
    return CALL_THIS(AT_CritSec_Leave, &guard);
}
