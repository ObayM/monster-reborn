#include "../decomp.h"

/* one node of the tree: three links, then the stored value and a nil flag */
typedef struct PluginSet_Node {
    struct PluginSet_Node *left;    /* 0x00 */
    struct PluginSet_Node *parent;  /* 0x04 */
    struct PluginSet_Node *right;   /* 0x08 */
    uint8_t value[0x10];            /* 0x0c, not touched here */
    uint32_t is_nil;                /* 0x1c */
} PluginSet_Node;

/* the container: two bytes, a byte, the sentinel head node and the node count */
typedef struct PluginSet_Tree {
    uint8_t first;              /* 0x00, taken from *b */
    uint8_t second;             /* 0x01, taken from *a */
    uint8_t pad[2];
    PluginSet_Node *head;       /* 0x04 */
    uint8_t byte8;              /* 0x08 */
    uint8_t pad2[3];
    uint32_t size;              /* 0x0c */
} PluginSet_Tree;

/* Constructs a tree/map container: stores two bytes, allocates a sentinel head node (creating the shared nil node on first use) */
GAME_FN(0x48ec60, THISCALL, uint8_t *, PluginSet_Construct, (PluginSet_Tree *self, uint8_t *a, uint8_t *b)) {
    uint32_t guard = 0;
    PluginSet_Node *nil;
    PluginSet_Node *node;

    self->first = *b;
    self->second = *a;
    self->byte8 = 0;

    CALL(CritSec_Enter, &guard);
    if (PluginSet_Nil == 0) {
        nil = (PluginSet_Node *)CALL(Mem_Alloc, 0x20);
        nil->parent = NULL;
        nil->is_nil = 1;
        PluginSet_Nil = (uint32_t)nil;
        nil->left = NULL;
        nil = (PluginSet_Node *)PluginSet_Nil;
        nil->right = NULL;
    }
    PluginSet_NilUsers += 1;
    nil = (PluginSet_Node *)PluginSet_Nil;

    node = (PluginSet_Node *)CALL(Mem_Alloc, 0x20);
    node->parent = nil;
    node->is_nil = 0;
    self->head = node;
    self->size = 0;
    node->left = node;
    node = self->head;
    node->right = node;

    CALL_THIS(AT_CritSec_Leave, &guard);
    return (uint8_t *)self;
}
