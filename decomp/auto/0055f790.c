#include "../pixels.h"

/* a node of the red-black tree behind the sound set, as MSVC6 lays it out */
typedef struct TreeNode {
    struct TreeNode *left;      /* 0x00 */
    struct TreeNode *parent;    /* 0x04  the header's parent is the root */
    struct TreeNode *right;     /* 0x08 */
    uint32_t key;               /* 0x0c */
    uint32_t black;             /* 0x10  0 = red, 1 = black */
} TreeNode;

/* the shared nil sentinel, read from the original's global */
static TreeNode *SetNil(void) { return GAME_VAR(TreeNode *, ADDR(Sound_SetNil)); }

/* the set object; only the header pointer and the node count are used here */
typedef struct SoundSet {
    uint32_t unknown0;          /* 0x00 */
    TreeNode *header;           /* 0x04 */
    uint32_t unknown1;          /* 0x08 */
    uint32_t count;             /* 0x0c */
} SoundSet;

/* recursively frees all nodes of a tree (RB-tree style, sentinel at Sound_SetNil) */
GAME_FN(0x55f790, THISCALL, uint32_t, SoundSet_EraseSubtree, (SoundSet *self, TreeNode *node)) {
    uint32_t lock = 0;
    CALL(CritSec_Enter, &lock);
    if (node != SetNil()) {
        do {
            CALL(SoundSet_EraseSubtree, self, node->right);
            TreeNode *next = node->left;
            CALL(Mem_Free, node);
            node = next;
        } while (node != SetNil());
    }
    return CALL_THIS(AT_CritSec_Leave, &lock);
}
