#include "../decomp.h"

typedef struct ListNode ListNode;
struct ListNode {
    uint32_t vtbl;   /* 0x00 */
    ListNode *owner; /* 0x04 */
    ListNode *next;  /* 0x08 */
    ListNode *prev;  /* 0x0c */
};
_Static_assert(offsetof(ListNode, vtbl) == 0 && offsetof(ListNode, owner) == 4 &&
               offsetof(ListNode, next) == 8 && offsetof(ListNode, prev) == 0xc, "ListNode");

/* initializes a list node and links it into a list, or leaves it unlinked */
GAME_FN(0x48fa80, CDECLCALL, void, SharedRef_CopyModule, (ListNode *node, ListNode *list)) {
    if (node == NULL) {
        return;
    }

    node->vtbl = ADDR(SharedRef_ModuleVtable);
    if (list->next == NULL) {
        node->next = NULL;
        node->prev = NULL;
        node->owner = list->owner;
        return;
    }

    node->next = list;
    node->prev = list->prev;
    list->prev->next = node;
    list->prev = node;
    node->owner = list->owner;
}
