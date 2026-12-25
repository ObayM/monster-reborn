#include "../decomp.h"

typedef struct TreeNode TreeNode;
struct TreeNode {
    TreeNode *next;   /* 0x00 */
    uint32_t field_04; /* 0x04 */
    TreeNode *child;  /* 0x08 */
};
_Static_assert(offsetof(TreeNode, next) == 0 && offsetof(TreeNode, child) == 8, "TreeNode");

/* recursively destroys a tree node list, stopping at the global sentinel */
GAME_FN(0x495fc0, THISCALL, uint32_t, TreeNode_DestroyRecursive, (void *self, TreeNode *node)) {
    uint32_t lock = (uint32_t)self;

    CALL(CritSec_Enter, (uint32_t)&lock);

    if (node != (TreeNode *)GAME_VAR(uint32_t, 0x5f3514)) {
        do {
            TreeNode *current = node;
            TreeNode *next;

            CALL(TreeNode_DestroyRecursive, (uint32_t)self, (uint32_t)current->child);
            next = current->next;
            CALL(sub_54a2d0, (uint32_t)current);
            node = next;
        } while (node != (TreeNode *)GAME_VAR(uint32_t, 0x5f3514));
    }

    return CALL_THIS(AT_sub_5c1ec9, (uint32_t)&lock);
}
