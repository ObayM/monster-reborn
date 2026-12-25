#include "../decomp.h"

/* reference-counted wrapper on a shared circular list; the last reference deletes the shared object */
typedef struct SharedRef SharedRef;
struct SharedRef {
    void **vtbl;        /* 0x00 */
    void **obj;         /* 0x04  shared object, vtable[3] takes the deleting-destructor slot */
    SharedRef *next;    /* 0x08  NULL when not sharing */
    SharedRef *prev;    /* 0x0c */
};
_Static_assert(offsetof(SharedRef, obj) == 4 && offsetof(SharedRef, next) == 8 && offsetof(SharedRef, prev) == 0xc, "SharedRef");

GAME_FN(0x4126b0, THISCALL, void, SharedRef_ReleaseGameScreen, (SharedRef *self)) {
    SharedRef *next = self->next;
    if (next != NULL) {
        if (next == self) {
            if (self->obj != NULL) {
                CALL_THIS(((uint32_t *)*self->obj)[3], self->obj, 1);
                self->prev = NULL;
                self->next = NULL;
                self->obj = NULL;
                return;
            }
        } else {
            next->prev = self->prev;
            self->prev->next = self->next;
        }
        self->prev = NULL;
        self->next = NULL;
    }
    self->obj = NULL;
}
