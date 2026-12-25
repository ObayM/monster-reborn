#include "../decomp.h"

typedef struct SharedRef SharedRef;
struct SharedRef {
    uint32_t vtbl;    /* 0x00 */
    uint32_t *obj;    /* 0x04 */
    SharedRef *next;  /* 0x08 */
    SharedRef *prev;  /* 0x0c */
};
_Static_assert(offsetof(SharedRef, vtbl) == 0x00 &&
               offsetof(SharedRef, obj) == 0x04 &&
               offsetof(SharedRef, next) == 0x08 &&
               offsetof(SharedRef, prev) == 0x0c, "SharedRef");

/* destructor for a shared-reference node, detaching from its circular list or destroying the shared object */
GAME_FN(0x417e40, THISCALL, void, SharedRef_DestructBustUpPicture, (SharedRef *self)) {
    self->vtbl = ADDR(SharedRef_BustUpPictureVtable);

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
