#include "../decomp.h"

/* destroys a shared reference, detaching it from its sharing ring and deleting the shared object if it was the last owner */
typedef struct SharedRef SharedRef;
struct SharedRef {
    uint32_t vtbl;      /* 0x00 */
    uint32_t *obj;      /* 0x04 */
    SharedRef *next;    /* 0x08 */
    SharedRef *prev;    /* 0x0c */
};
_Static_assert(offsetof(SharedRef, vtbl) == 0 &&
               offsetof(SharedRef, obj) == 0x04 &&
               offsetof(SharedRef, next) == 0x08 &&
               offsetof(SharedRef, prev) == 0x0c, "SharedRef");

GAME_FN(0x44e150, THISCALL, void, SharedRef_DestructTutorial, (SharedRef *self)) {
    self->vtbl = ADDR(SharedRef_TutorialVtable);

    SharedRef *n = self->next;
    if (n != NULL) {
        if (n == self) {
            if (self->obj != NULL) {
                uint32_t *vtable = (uint32_t *)*self->obj;
                CALL_THIS(vtable[0], self->obj, 1);
            }
        } else {
            n->prev = self->prev;
            self->prev->next = self->next;
        }
        self->prev = NULL;
        self->next = NULL;
    }
    self->obj = NULL;
    self->vtbl = ADDR(SharedRef_BaseVtable);
}
