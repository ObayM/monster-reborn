#include "../decomp.h"

/* destructor/base initializer: sets vtable, unlinks from shared ref list and resets obj */
typedef struct SharedRef SharedRef;
struct SharedRef {
    void **vtbl;     /* 0x00 */
    void **obj;      /* 0x04 */
    SharedRef *next; /* 0x08 */
    SharedRef *prev; /* 0x0c */
};
_Static_assert(offsetof(SharedRef, obj) == 4 && offsetof(SharedRef, next) == 8 &&
               offsetof(SharedRef, prev) == 0xc, "SharedRef");

GAME_FN(0x44e090, THISCALL, void, SharedRef_DestructPopup, (SharedRef *self)) {
    self->vtbl = (void **)ADDR(SharedRef_PopupVtable);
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
    self->vtbl = (void **)ADDR(SharedRef_BaseVtable);
}
