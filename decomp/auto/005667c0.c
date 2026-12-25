#include "../types/win_app.h"

typedef struct ListNode ListNode;
struct ListNode {
    ListNode *next; /* 0x00 */
    ListNode *prev; /* 0x04 */
};

typedef struct ClearListObj ClearListObj;
struct ClearListObj {
    uint8_t unknown0[4];    /* 0x00 */
    ListNode *sentinel;     /* 0x04  the list is a ring through it */
    uint32_t count;         /* 0x08 */
    Lockable lockable;      /* 0x0c */
};
_Static_assert(offsetof(ClearListObj, sentinel) == 0x04 && offsetof(ClearListObj, count) == 0x08 &&
               offsetof(ClearListObj, lockable) == 0x0c, "ClearListObj");

/* frees every node on the handler list, then the sentinel */
GAME_FN(0x5667c0, THISCALL, void, WindowHandlers_Clear, (ClearListObj *self)) {
    ListNode *sentinel;
    ListNode *node;

    CALL(Lockable_Destruct, &self->lockable);

    sentinel = self->sentinel;
    node = sentinel->next;
    while (node != sentinel) {
        ListNode *next = node->next;
        node->prev->next = next;
        next->prev = node->prev;
        CALL(Mem_Free, node);
        self->count--;
        node = next;
    }

    CALL(Mem_Free, self->sentinel);
    self->sentinel = NULL;
    self->count = 0;
}
