#include "../decomp.h"

/* constructor for a circular-list node: sets vtable and owner; self-links if flag is set, otherwise clears links */
typedef struct ListNode ListNode;
struct ListNode {
    void *vtbl;         /* 0x00 */
    uint32_t owner;     /* 0x04 */
    ListNode *next;     /* 0x08 */
    ListNode *prev;     /* 0x0c */
};
_Static_assert(offsetof(ListNode, owner) == 4 && offsetof(ListNode, next) == 8 && offsetof(ListNode, prev) == 0xc, "ListNode");

GAME_FN(0x448c20, THISCALL, ListNode *, SharedRef_ConstructTextStyle, (ListNode *self, uint32_t owner, uint32_t flag)) {
    self->owner = owner;
    self->vtbl = (void *)(ADDR(TextLayoutRef_BaseVtable) + 0x28);
    if ((uint8_t)flag != 0) {
        self->prev = self;
        self->next = self;
    } else {
        self->prev = NULL;
        self->next = NULL;
    }
    return self;
}
