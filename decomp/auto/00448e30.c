#include "../decomp.h"

/* constructor for a circular-list node: stores obj, sets vtable, links to self if flag set else clears links */
typedef struct ListNode ListNode;
struct ListNode {
    void *vtbl;         /* 0x00 */
    uint32_t obj;       /* 0x04 */
    ListNode *next;     /* 0x08 */
    ListNode *prev;     /* 0x0c */
};
_Static_assert(offsetof(ListNode, obj) == 4 && offsetof(ListNode, next) == 8 && offsetof(ListNode, prev) == 0xc, "ListNode");

GAME_FN(0x448e30, THISCALL, ListNode *, SharedRef_ConstructQuestionWindow, (ListNode *self, uint32_t obj, uint32_t flag)) {
    self->obj = obj;
    self->vtbl = (void *)ADDR(QuestionWindowRef_Vtable);
    if ((uint8_t)flag != 0) {
        self->prev = self;
        self->next = self;
        return self;
    }
    self->prev = NULL;
    self->next = NULL;
    return self;
}
