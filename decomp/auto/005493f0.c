#include "../decomp.h"

/* unlink every node of a circular doubly linked list whose value matches, then free it */
typedef struct ListNode_5493f0 ListNode_5493f0;
struct ListNode_5493f0 {
    ListNode_5493f0 *next; /* 0x00 */
    ListNode_5493f0 *prev; /* 0x04 */
    uint32_t value;        /* 0x08 */
};
_Static_assert(offsetof(ListNode_5493f0, value) == 8, "ListNode_5493f0");

GAME_FN(0x5493f0, THISCALL, void, List_RemoveAllByValue, (uint32_t *self, uint32_t value)) {
    ListNode_5493f0 *sentinel = (ListNode_5493f0 *)self[1];
    ListNode_5493f0 *node = sentinel->next;
    if (node == sentinel)
        return;
    do {
        if (node->value == value) {
            ListNode_5493f0 *next = node->next;
            node->prev->next = next;
            next->prev = node->prev;
            CALL(Mem_Free, node);
            self[2] = self[2] - 1;
            node = next;
        } else {
            node = node->next;
        }
    } while (node != (ListNode_5493f0 *)self[1]);
}
