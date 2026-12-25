#include "../decomp.h"

/* constructor: sets vtable, stores a value at +4, and makes a self-linked (circular) node if flag is set, else NULL links */
typedef struct LinkNode LinkNode;
struct LinkNode {
    void *vtbl;         /* 0x00 */
    uint32_t value;     /* 0x04 */
    LinkNode *next;     /* 0x08 */
    LinkNode *prev;     /* 0x0c */
};
_Static_assert(offsetof(LinkNode, value) == 4 && offsetof(LinkNode, next) == 8 && offsetof(LinkNode, prev) == 0xc, "LinkNode");

GAME_FN(0x486070, THISCALL, LinkNode *, SharedRef_ConstructFileWindow, (LinkNode *self, uint32_t value, uint32_t flag)) {
    self->value = value;
    self->vtbl = (void *)ADDR(FileWindowRef_Vtable);
    if ((uint8_t)flag != 0) {
        self->prev = self;
        self->next = self;
        return self;
    }
    self->prev = NULL;
    self->next = NULL;
    return self;
}
