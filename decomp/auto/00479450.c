#include "../decomp.h"

typedef struct ListNode_479450 ListNode_479450;
struct ListNode_479450 {
    uint32_t vtbl;              /* 0x00 */
    uint32_t value;             /* 0x04 */
    ListNode_479450 *next;      /* 0x08 */
    ListNode_479450 *prev;      /* 0x0c */
};
_Static_assert(offsetof(ListNode_479450, value) == 4 && offsetof(ListNode_479450, next) == 8 && offsetof(ListNode_479450, prev) == 0xc, "ListNode_479450");

/* constructs a node and links it into the circular list of another node (copy-constructor style) */
GAME_FN(0x479450, CDECLCALL, ListNode_479450 *, SharedRef_CopyTile, (ListNode_479450 *self, ListNode_479450 *src)) {
    if (self == NULL) {
        return self;
    }
    self->vtbl = STR(0x5db7f8, "p}G");
    if (src->next != NULL) {
        self->next = src;
        self->prev = src->prev;
        src->prev->next = self;
        src->prev = self;
        self->value = src->value;
        return self;
    }
    self->next = NULL;
    self->prev = NULL;
    self->value = src->value;
    return self;
}
