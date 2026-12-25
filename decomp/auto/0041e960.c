#include "../decomp.h"

/* init a circular-list node: sets vtable and obj, and links next/prev to itself or NULL */
typedef struct ListNode ListNode;
struct ListNode {
    uint32_t vtbl;      /* 0x00 */
    uint32_t obj;       /* 0x04 */
    ListNode *next;     /* 0x08 */
    ListNode *prev;     /* 0x0c */
};
_Static_assert(offsetof(ListNode, obj) == 4 && offsetof(ListNode, next) == 8 && offsetof(ListNode, prev) == 0xc, "ListNode");

GAME_FN(0x41e960, THISCALL, ListNode *, SharedRef_InitCardView, (ListNode *self, uint32_t obj, uint32_t shared)) {
    self->obj = obj;
    self->vtbl = ADDR(SharedRef_CardViewVtable);
    if ((uint8_t)shared != 0) {
        self->prev = self;
        self->next = self;
        return self;
    }
    self->prev = NULL;
    self->next = NULL;
    return self;
}
