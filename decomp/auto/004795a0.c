#include "../decomp.h"

/* constructs a node and links it into a circular list headed by `list` (or starts it unlinked if the list's [8] is NULL) */
typedef struct LNode LNode;
struct LNode {
    void *vtbl;     /* 0x00 */
    uint32_t data;  /* 0x04 */
    LNode *next;    /* 0x08 */
    LNode *prev;    /* 0x0c */
};
_Static_assert(offsetof(LNode, data) == 4 && offsetof(LNode, next) == 8 && offsetof(LNode, prev) == 0xc, "LNode");

GAME_FN(0x4795a0, CDECLCALL, LNode *, SharedRef_CopyNumber, (LNode *node, LNode *list)) {
    if (node == NULL) {
        return node;
    }
    node->vtbl = (void *)ADDR(NumberRef_Vtable);
    if (list->next != NULL) {
        node->next = list;
        node->prev = list->prev;
        list->prev->next = node;
        list->prev = node;
        node->data = list->data;
        return node;
    }
    node->next = NULL;
    node->prev = NULL;
    node->data = list->data;
    return node;
}
