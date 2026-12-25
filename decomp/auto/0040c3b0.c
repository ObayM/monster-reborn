#include "../decomp.h"

/* constructor for a circular-list node: stores the value, sets the vtable and links to itself or to nothing */
typedef struct ListNode ListNode;
struct ListNode {
    void *vtbl;         /* 0x00 */
    uint32_t value;     /* 0x04 */
    ListNode *next;     /* 0x08 */
    ListNode *prev;     /* 0x0c */
};
_Static_assert(offsetof(ListNode, value) == 4 && offsetof(ListNode, next) == 8 && offsetof(ListNode, prev) == 0xc, "ListNode");

GAME_FN(0x40c3b0, THISCALL, ListNode *, SharedRef_InitEffect, (ListNode *self, uint32_t value, uint32_t flag)) {
    self->value = value;
    self->vtbl = (void *)ADDR(EffectRef_Vtable);
    if ((uint8_t)flag != 0) {
        self->prev = self;
        self->next = self;
    } else {
        self->prev = NULL;
        self->next = NULL;
    }
    return self;
}
