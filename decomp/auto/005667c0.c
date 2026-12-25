#include "../decomp.h"

typedef struct ListNode ListNode;
struct ListNode {
    ListNode *next; /* 0x00 */
    ListNode *prev; /* 0x04 */
};

typedef struct ClearListObj {
    uint8_t unknown0[4]; /* 0x00 */
    ListNode *sentinel;  /* 0x04 */
    uint32_t count;      /* 0x08 */
    uint8_t sub_0c;      /* 0x0c */
} ClearListObj;
_Static_assert(offsetof(ClearListObj, sentinel) == 0x04 && offsetof(ClearListObj, count) == 0x08 &&
               offsetof(ClearListObj, sub_0c) == 0x0c, "ClearListObj");

GAME_FN(0x5667c0, THISCALL, void, WindowHandlers_Clear, (ClearListObj *self)) {
    ListNode *sentinel;
    ListNode *node;

    CALL(Lockable_Destruct, &self->sub_0c);

    sentinel = self->sentinel;
    node = sentinel->next;
    while (node != sentinel) {
        ListNode *next = node->next;
        node->prev->next = node->next;
        node->next->prev = node->prev;
        CALL(Mem_Free, node);
        self->count = self->count - 1;
        node = next;
    }

    CALL(Mem_Free, self->sentinel);
    self->sentinel = NULL;
    self->count = 0;
}
