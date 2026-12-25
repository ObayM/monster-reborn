#include "../decomp.h"

/* call virtual slot 2 of every item in the list whose flag at +0xc is set */
typedef struct ListNode_549450 ListNode_549450;
struct ListNode_549450 {
    ListNode_549450 *next; /* 0x00 */
    ListNode_549450 *prev; /* 0x04 */
    uint32_t *item;        /* 0x08 */
};
_Static_assert(offsetof(ListNode_549450, item) == 8, "ListNode_549450");

GAME_FN(0x549450, THISCALL, void, HookList_Draw, (void *self, uint32_t arg)) {
    ListNode_549450 *sentinel = FIELD(ListNode_549450 *, self, 4);
    for (ListNode_549450 *node = sentinel->next; node != FIELD(ListNode_549450 *, self, 4); node = node->next) {
        uint32_t *item = node->item;
        if (FIELD(uint8_t, item, 0xc) != 0)
            CALL_THIS(((uint32_t *)item[0])[2], item, arg);
    }
}
