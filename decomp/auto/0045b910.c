#include "../decomp.h"

/* detaches a shared object reference and resets its vtable */
typedef struct SharedRef SharedRef;
struct SharedRef {
    uint32_t vtbl;          /* 0x00 */
    void **obj;             /* 0x04 */
    SharedRef *next;        /* 0x08 */
    SharedRef *prev;        /* 0x0c */
};
_Static_assert(offsetof(SharedRef, vtbl) == 0 && offsetof(SharedRef, obj) == 4 &&
               offsetof(SharedRef, next) == 8 && offsetof(SharedRef, prev) == 0xc,
               "SharedRef");

GAME_FN(0x45b910, THISCALL, void, SharedRef_DestructTextObject, (SharedRef *self)) {
    self->vtbl = ADDR(SharedRef_TextObjectVtable);
    if (self->next != NULL) {
        if (self->next == self) {
            if (self->obj != NULL) {
                CALL_THIS(((uint32_t *)*self->obj)[0], self->obj, 1);
            }
        } else {
            self->next->prev = self->prev;
            self->prev->next = self->next;
        }
        self->prev = NULL;
        self->next = NULL;
    }
    self->obj = NULL;
    self->vtbl = ADDR(SharedRef_BaseVtable);
}
