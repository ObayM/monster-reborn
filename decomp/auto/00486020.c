#include "../decomp.h"

/* constructor for a circular-list node: sets vtable, stores a value, and links to itself or to NULL depending on a flag */
typedef struct ListNode ListNode;
struct ListNode {
    uint32_t vtbl;      /* 0x00 */
    uint32_t value;     /* 0x04 */
    ListNode *next;     /* 0x08 */
    ListNode *prev;     /* 0x0c */
};
_Static_assert(offsetof(ListNode, vtbl) == 0 && offsetof(ListNode, value) == 4 && offsetof(ListNode, next) == 8 && offsetof(ListNode, prev) == 0xc, "ListNode");

GAME_FN(0x486020, THISCALL, ListNode *, SharedRef_ConstructInput, (ListNode *self, uint32_t value, uint32_t flag)) {
    self->value = value;
    self->vtbl = ADDR(SharedRef_InputVtable);
    if ((uint8_t)flag != 0) {
        self->prev = self;
        self->next = self;
        return self;
    }
    self->prev = NULL;
    self->next = NULL;
    return self;
}
