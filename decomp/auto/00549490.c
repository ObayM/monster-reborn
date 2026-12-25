#include "../decomp.h"

/* first virtual method of everything in the list that is switched on */
typedef struct ListNode_549490 ListNode_549490;
struct ListNode_549490 {
    ListNode_549490 *next; /* 0x00 */
    ListNode_549490 *prev; /* 0x04 */
    uint32_t *item;        /* 0x08 */
};
_Static_assert(offsetof(ListNode_549490, item) == 8, "ListNode_549490");

GAME_FN(0x549490, THISCALL, void, HookList_DrawGdi, (uint8_t *self, uint32_t arg)) {
    ListNode_549490 *sentinel = *(ListNode_549490 **)(self + 4);
    for (ListNode_549490 *node = sentinel->next; node != *(ListNode_549490 **)(self + 4); node = node->next) {
        uint32_t *obj = node->item;
        if (FIELD(uint8_t, obj, 0xc) != 0)
            CALL_THIS(*(uint32_t *)obj[0], obj, arg);
    }
}
