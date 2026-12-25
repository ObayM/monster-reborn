#include "../decomp.h"

/* links a new node into a circular list headed by another node, and sets its vtable */
typedef struct ListNode ListNode;
struct ListNode {
    void *vtbl;         /* 0x00 */
    uint32_t data;      /* 0x04 */
    ListNode *next;     /* 0x08 */
    ListNode *prev;     /* 0x0c */
};
_Static_assert(offsetof(ListNode, data) == 4 && offsetof(ListNode, next) == 8 && offsetof(ListNode, prev) == 0xc, "ListNode");

GAME_FN(0x41ed00, CDECLCALL, ListNode *, SharedRef_CopyCardView, (ListNode *node, ListNode *head)) {
    if (node != NULL) {
        node->vtbl = (void *)ADDR(SharedRef_CardViewVtable);
        if (head->next != NULL) {
            node->next = head;
            node->prev = head->prev;
            head->prev->next = node;
            head->prev = node;
            node->data = head->data;
            return node;
        }
        node->next = NULL;
        node->prev = NULL;
        node->data = head->data;
    }
    return node;
}
