#include "../decomp.h"

/* unlinks a node from a circular doubly linked list, destroys it, decrements the owner count, and outputs its next link */
typedef struct ListNode ListNode;
struct ListNode {
    ListNode *next; /* 0x00 */
    ListNode *prev; /* 0x04 */
};
_Static_assert(offsetof(ListNode, next) == 0 && offsetof(ListNode, prev) == 4, "ListNode");

typedef struct CountedList CountedList;
struct CountedList {
    uint32_t field0; /* 0x00 */
    uint32_t field4; /* 0x04 */
    uint32_t count;  /* 0x08 */
};
_Static_assert(offsetof(CountedList, count) == 8, "CountedList");

GAME_FN(0x567290, THISCALL, uint32_t, List_RemoveNode_567290, (CountedList *self, uint32_t *out_next, ListNode *node)) {
    uint32_t saved_next = (uint32_t)node->next;

    node->prev->next = node->next;
    node->next->prev = node->prev;

    CALL_CDECL(0x54a2d0, node);

    self->count = self->count - 1;
    *out_next = saved_next;

    return (uint32_t)out_next;
}
