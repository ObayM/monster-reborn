#include "../pixels.h"

/* a node of the red-black tree. The head's parent is the root, its left and right the first and last node */
typedef struct TreeNode TreeNode;
struct TreeNode {
    TreeNode *left;
    TreeNode *parent;
    TreeNode *right;
};

typedef struct {
    uint32_t unknown_0;
    TreeNode *head;
    uint32_t unknown_8;
    uint32_t size;
} Tree;

/* std::map/set-style erase(first, last): clears the whole tree when the range is everything, else erases one node at a time */
GAME_FN(0x412cd0, THISCALL, uint32_t *, DwordMap_EraseRange, (Tree *self, uint32_t *out, TreeNode *first, TreeNode *last)) {
    uint32_t lock[2];
    uint32_t erased[2];

    if (self->size != 0 && first == self->head->left && last == self->head) {
        CALL(CritSec_Enter, &lock[0]);
        TreeNode *node = self->head->parent;
        CALL(CritSec_Enter, &last);
        while (node != (TreeNode *)DwordMap_Nil) {
            CALL(DwordMap_DeleteSubtree, self, node->right);
            TreeNode *left = node->left;
            CALL(Mem_Free, node);
            node = left;
        }
        CALL_THIS(AT_CritSec_Leave, &last);
        self->head->parent = (TreeNode *)DwordMap_Nil;
        self->size = 0;
        self->head->left = self->head;
        self->head->right = self->head;
        *out = (uint32_t)self->head->left;
        CALL_THIS(AT_CritSec_Leave, &lock[0]);
        return out;
    }

    while (first != last) {
        TreeNode *node = first;
        CALL(DwordMap_Next, &first);
        CALL(DwordMap_EraseNode, self, &erased[0], node);
    }
    *out = (uint32_t)first;
    return out;
}
