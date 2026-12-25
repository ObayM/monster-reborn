#include "../decomp.h"

/* destructor for a shared circular reference node; releases the shared object if last */
typedef struct RefNode RefNode;
struct RefNode {
    uint32_t vtbl;    /* 0x00 */
    uint32_t obj;     /* 0x04 */
    RefNode *next;    /* 0x08 */
    RefNode *prev;    /* 0x0c */
};
_Static_assert(offsetof(RefNode, vtbl) == 0x00 && offsetof(RefNode, obj) == 0x04 &&
               offsetof(RefNode, next) == 0x08 && offsetof(RefNode, prev) == 0x0c, "RefNode");

GAME_FN(0x448fd0, THISCALL, void, SharedRef_DestructPanel, (RefNode *self)) {
    self->vtbl = ADDR(PanelRef_Vtable);

    if (self->next != NULL) {
        if (self->next == self) {
            if (self->obj != 0) {
                uint32_t vtable = *(uint32_t *)self->obj;
                CALL_THIS(*(uint32_t *)vtable, (void *)self->obj, 1);
            }
        } else {
            self->next->prev = self->prev;
            self->prev->next = self->next;
        }
        self->prev = NULL;
        self->next = NULL;
    }

    self->obj = 0;
    self->vtbl = ADDR(SharedRef_BaseVtable);
}
