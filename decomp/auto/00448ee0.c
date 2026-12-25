#include "../decomp.h"

/* constructor for a circular-list node: sets vtable and value, links to itself when flag is nonzero */
typedef struct ListNode ListNode;
struct ListNode {
    void *vtbl;         /* 0x00 */
    uint32_t value;     /* 0x04 */
    ListNode *next;     /* 0x08 */
    ListNode *prev;     /* 0x0c */
};
_Static_assert(offsetof(ListNode, value) == 4 && offsetof(ListNode, next) == 8 && offsetof(ListNode, prev) == 0xc, "ListNode");

GAME_FN(0x448ee0, THISCALL, ListNode *, SharedRef_ConstructNoticeWindow, (ListNode *self, uint32_t value, uint32_t flag)) {
    self->value = value;
    self->vtbl = (void *)ADDR(NoticeWindowRef_Vtable);
    if ((uint8_t)flag != 0) {
        self->prev = self;
        self->next = self;
        return self;
    }
    self->prev = NULL;
    self->next = NULL;
    return self;
}
