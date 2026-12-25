#include "../decomp.h"

/* tears down / unlinks a shared-object reference node and resets its vtable pointer */
typedef struct RefNode RefNode;
struct RefNode {
    uint32_t vtbl;   /* 0x00 */
    uint32_t obj;    /* 0x04 */
    RefNode *next;   /* 0x08 */
    RefNode *prev;   /* 0x0c */
};
_Static_assert(offsetof(RefNode, obj) == 4 && offsetof(RefNode, next) == 8 && offsetof(RefNode, prev) == 0xc, "RefNode");

GAME_FN(0x4a7b20, THISCALL, void, SharedRef_DestructRect, (RefNode *self)) {
    RefNode *n = self->next;
    self->vtbl = (uint32_t)ADDR(RectRef_Vtable);
    if (n != 0) {
        if (n == self) {
            CALL(Mem_Free, self->obj);
            self->prev = 0;
            self->next = 0;
            self->obj = 0;
            self->vtbl = (uint32_t)ADDR(SharedRef_BaseVtable);
            return;
        }
        n->prev = self->prev;
        self->prev->next = self->next;
        self->prev = 0;
        self->next = 0;
    }
    self->obj = 0;
    self->vtbl = (uint32_t)ADDR(SharedRef_BaseVtable);
}
