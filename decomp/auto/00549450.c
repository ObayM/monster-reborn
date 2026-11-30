#include "../decomp.h"

/* iterate a circular list (sentinel at this+4); for each node whose item has flag at +0xc set, call item vtable[2](arg) */
typedef struct ListNode_549450 ListNode_549450;
struct ListNode_549450 {
    ListNode_549450 *next; /* 0x00 */
    ListNode_549450 *prev; /* 0x04 */
    uint32_t *item;        /* 0x08 */
};
_Static_assert(offsetof(ListNode_549450, item) == 8, "ListNode_549450");

GAME_FN(0x549450, THISCALL, void, List_NotifyActive_549450, (void *self, uint32_t arg)) {
    ListNode_549450 *head = FIELD(ListNode_549450 *, self, 4);
    ListNode_549450 *n = head->next;
    if (n != head) {
        do {
            uint32_t *item = n->item;
            if (FIELD(uint8_t, item, 0xc) != 0) {
                CALL_THIS(((uint32_t *)item[0])[2], item, arg);
            }
            n = n->next;
        } while (n != FIELD(ListNode_549450 *, self, 4));
    }
}
