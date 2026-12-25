#include "../decomp.h"

typedef struct Node477760 Node477760;
struct Node477760 {
    void *vtbl;          /* 0x00 */
    uint32_t value;      /* 0x04 */
    Node477760 *prev;    /* 0x08 */
    Node477760 *next;    /* 0x0c */
};
_Static_assert(offsetof(Node477760, value) == 4 && offsetof(Node477760, prev) == 8 &&
               offsetof(Node477760, next) == 0xc, "Node477760");

/* initializes a list node; self-links it when the flag is non-zero */
GAME_FN(0x477760, THISCALL, void, SharedRef_ConstructBadge, (Node477760 *self, uint32_t value, uint8_t selfLink)) {
    self->value = value;
    self->vtbl = (void *)ADDR(BadgeRef_Vtable);
    if (selfLink != 0) {
        self->next = self;
        self->prev = self;
    } else {
        self->next = NULL;
        self->prev = NULL;
    }
}
