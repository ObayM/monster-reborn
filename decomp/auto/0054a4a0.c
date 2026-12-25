#include "../pixels.h"

/* one node of the tree, as the original lays it out */
typedef struct PoolTreeNode {
    uint32_t left;       /* 0x00 */
    uint32_t parent;     /* 0x04 */
    uint32_t right;      /* 0x08 */
    uint32_t unused;     /* 0x0c, never touched here */
    uint32_t is_nil;     /* 0x10 */
} PoolTreeNode;

/* the container itself: two bytes copied in, the head node and a count */
typedef struct PoolTree {
    uint8_t a;              /* 0x00 */
    uint8_t b;              /* 0x01 */
    PoolTreeNode *head;     /* 0x04 */
    uint8_t spare;          /* 0x08 */
    uint32_t count;         /* 0x0c */
} PoolTree;

/* constructs a small container (std::map/set-like) with a lazily allocated shared sentinel node */
GAME_FN(0x54a4a0, THISCALL, uint8_t *, PoolTree_Construct, (PoolTree *self, uint8_t *a, uint8_t *b)) {
    uint32_t lock = 0;
    PoolTreeNode *nil;
    PoolTreeNode *head;
    PoolTreeNode *node;

    self->a = *b;
    self->b = *a;
    self->spare = 0;
    CALL(CritSec_Enter, &lock);
    if (PoolTree_Nil == 0) {
        nil = (PoolTreeNode *)CALL(Mem_Alloc, 0x14);
        nil->parent = 0;
        nil->is_nil = 1;
        PoolTree_Nil = (uint32_t)nil;
        nil->left = 0;
        GAME_VAR(uint32_t *, ADDR(PoolTree_Nil))[2] = 0;
    }
    PoolTree_NilUsers++;
    head = (PoolTreeNode *)PoolTree_Nil;
    node = (PoolTreeNode *)CALL(Mem_Alloc, 0x14);
    node->parent = (uint32_t)head;
    node->is_nil = 0;
    self->head = node;
    self->count = 0;
    node->left = (uint32_t)node;
    node = self->head;
    node->right = (uint32_t)node;
    CALL_THIS(AT_CritSec_Leave, &lock);
    return (uint8_t *)self;
}
