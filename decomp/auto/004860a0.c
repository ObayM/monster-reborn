#include "../decomp.h"

/* releases the shared-object link and resets the object's vtable to the base class */
typedef struct SharedRef SharedRef;
struct SharedRef {
    uint32_t vtable;       /* 0x00 */
    void **obj;            /* 0x04 */
    SharedRef *next;       /* 0x08 */
    SharedRef *prev;       /* 0x0c */
};
_Static_assert(offsetof(SharedRef, vtable) == 0x00 &&
               offsetof(SharedRef, obj) == 0x04 &&
               offsetof(SharedRef, next) == 0x08 &&
               offsetof(SharedRef, prev) == 0x0c, "SharedRef");

GAME_FN(0x4860a0, THISCALL, void, SharedRef_DestructFileWindow, (SharedRef *self)) {
    self->vtable = ADDR(FileWindowRef_Vtable);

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
    self->vtable = ADDR(BaseRef_Vtable);
}
