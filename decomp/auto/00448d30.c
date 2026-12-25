#include "../decomp.h"

/* releases a shared reference and resets the object to its base vtable */
typedef struct SharedRef SharedRef;
struct SharedRef {
    uint32_t vtbl;      /* 0x00 */
    uint32_t obj;       /* 0x04 */
    SharedRef *next;    /* 0x08 */
    SharedRef *prev;    /* 0x0c */
};
_Static_assert(offsetof(SharedRef, vtbl) == 0x00 &&
               offsetof(SharedRef, obj) == 0x04 &&
               offsetof(SharedRef, next) == 0x08 &&
               offsetof(SharedRef, prev) == 0x0c, "SharedRef");

GAME_FN(0x448d30, THISCALL, void, SharedRef_DestructInput, (SharedRef *self)) {
    SharedRef *next;
    uint32_t prev;

    self->vtbl = ADDR(SharedRef_InputVtable);
    next = self->next;
    if (next != NULL) {
        if (next == self) {
            if (self->obj != 0) {
                CALL_THIS(((uint32_t *)*(uint32_t *)self->obj)[0x24 / 4], (void *)self->obj, 1);
            }
        } else {
            prev = (uint32_t)self->prev;
            next->prev = (SharedRef *)prev;
            prev = (uint32_t)self->prev;
            next = self->next;
            ((SharedRef *)prev)->next = next;
        }
        self->prev = NULL;
        self->next = NULL;
    }
    self->obj = 0;
    self->vtbl = ADDR(SharedRef_BaseVtable);
}
