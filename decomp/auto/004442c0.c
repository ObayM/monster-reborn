#include "../decomp.h"

typedef struct ListNode ListNode;
struct ListNode {
    ListNode *next;  /* 0x00 */
    ListNode *prev;  /* 0x04 */
    void *vtbl;      /* 0x08  object embedded here; first field is its vtable pointer */
};
_Static_assert(offsetof(ListNode, next) == 0 && offsetof(ListNode, prev) == 4 &&
               offsetof(ListNode, vtbl) == 8, "ListNode");

typedef struct ListHead ListHead;
struct ListHead {
    uint32_t unknown0;  /* 0x00 */
    ListNode *sentinel; /* 0x04  sentinel node of the circular list */
    int32_t count;      /* 0x08 */
};
_Static_assert(offsetof(ListHead, sentinel) == 4 && offsetof(ListHead, count) == 8, "ListHead");

/* destroys every embedded object in a circular list, frees all nodes plus the sentinel */
GAME_FN(0x4442c0, THISCALL, uint32_t, List_Clear_4442c0, (ListHead *self)) {
    ListNode *sentinel = self->sentinel;
    ListNode *node = sentinel->next;

    while (node != sentinel) {
        ListNode *next = node->next;
        node->prev->next = node->next;
        node->next->prev = node->prev;
        void **vtbl = (void **)node->vtbl;
        CALL_THIS(vtbl[0], &node->vtbl, 0);
        CALL_CDECL(0x54a2d0, node);
        self->count--;
        node = next;
    }

    CALL_CDECL(0x54a2d0, self->sentinel);
    self->sentinel = NULL;
    self->count = 0;
    return 0;
}
