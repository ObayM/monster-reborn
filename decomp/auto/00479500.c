#include "../decomp.h"

/* construct a node and link it into the circular list of the owner (param_2), copying owner's field 4 */
typedef struct ListNode ListNode;
struct ListNode {
    void *vtbl;         /* 0x00 */
    uint32_t f4;        /* 0x04 */
    ListNode *next;     /* 0x08 */
    ListNode *prev;     /* 0x0c */
};
_Static_assert(offsetof(ListNode, f4) == 4 && offsetof(ListNode, next) == 8 && offsetof(ListNode, prev) == 0xc, "ListNode");

GAME_FN(0x479500, CDECLCALL, ListNode *, SharedRef_CopyArray, (ListNode *node, ListNode *owner)) {
    if (node == NULL) {
        return node;
    }
    node->vtbl = (void *)ADDR(SharedRef_ArrayVtable);
    if (owner->next != NULL) {
        node->next = owner;
        node->prev = owner->prev;
        owner->prev->next = node;
        owner->prev = node;
        node->f4 = owner->f4;
        return node;
    }
    node->next = NULL;
    node->prev = NULL;
    node->f4 = owner->f4;
    return node;
}
