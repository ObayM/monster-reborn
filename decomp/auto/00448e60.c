#include "../decomp.h"

/* destructor-like release for a shared/ref-counted object: resets vtable and unlinks from its shared list */
typedef struct SharedRef SharedRef;
struct SharedRef {
    uint32_t vtbl;   /* 0x00 */
    void *obj;       /* 0x04 */
    SharedRef *next; /* 0x08 */
    SharedRef *prev; /* 0x0c */
};
_Static_assert(offsetof(SharedRef, vtbl) == 0 && offsetof(SharedRef, obj) == 4 &&
               offsetof(SharedRef, next) == 8 && offsetof(SharedRef, prev) == 0xc, "SharedRef");

GAME_FN(0x448e60, THISCALL, void, SharedRef_DestructQuestionWindow, (SharedRef *self)) {
    self->vtbl = ADDR(QuestionWindowRef_Vtable);

    if (self->next) {
        if (self->next == self) {
            if (self->obj) {
                uint32_t vtbl = *(uint32_t *)self->obj;
                uint32_t fn = *(uint32_t *)vtbl;
                CALL_THIS(fn, self->obj, 1);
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
