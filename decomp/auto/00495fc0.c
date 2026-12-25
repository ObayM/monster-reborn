#include "../pixels.h"

typedef struct TreeNode TreeNode;
struct TreeNode {
    TreeNode *next;   /* 0x00 */
    uint32_t field_04; /* 0x04 */
    TreeNode *child;  /* 0x08 */
};
_Static_assert(offsetof(TreeNode, next) == 0 && offsetof(TreeNode, child) == 8, "TreeNode");

/* recursively destroys a tree node list, stopping at the global sentinel */
GAME_FN(0x495fc0, THISCALL, uint32_t, ComMap_DestroyNodes, (void *self, TreeNode *node)) {
    uint32_t lock = (uint32_t)self;

    CALL(CritSec_Enter, (uint32_t)&lock);

    while (node != (TreeNode *)ComMap_Nil) {
        TreeNode *current = node;
        CALL(ComMap_DestroyNodes, self, current->child);
        TreeNode *next = current->next;
        CALL(Mem_Free, current);
        node = next;
    }

    return CALL_THIS(AT_CritSec_Leave, (uint32_t)&lock);
}
