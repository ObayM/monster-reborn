#include "../decomp.h"

/* constructor for a circular-list node: sets owner, vtable, and self-links when flag is set */
typedef struct ListNode ListNode;
struct ListNode {
    void **vtbl;        /* 0x00 */
    uint32_t owner;     /* 0x04 */
    ListNode *next;     /* 0x08 */
    ListNode *prev;     /* 0x0c */
};
_Static_assert(offsetof(ListNode, owner) == 4 && offsetof(ListNode, next) == 8 && offsetof(ListNode, prev) == 0xc, "ListNode");

GAME_FN(0x54da70, THISCALL, ListNode *, SurfaceFactoryRef_Construct, (ListNode *self, uint32_t owner, uint32_t flag)) {
    self->owner = owner;
    self->vtbl = (void **)ADDR(SurfaceFactoryRef_Vtable);
    if ((uint8_t)flag != 0) {
        self->prev = self;
        self->next = self;
        return self;
    }
    self->prev = NULL;
    self->next = NULL;
    return self;
}
