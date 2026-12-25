#include "../decomp.h"

/* reference-count-like release: unlinks from the shared circular list and destroys the object (cdecl dtor) when last */
typedef struct Ref Ref;
struct Ref {
    uint32_t field0; /* 0x00 */
    void *obj;       /* 0x04  object destroyed by the cdecl dtor when this is the last ref */
    Ref *next;       /* 0x08  shares with others; == self when sole user */
    Ref *prev;       /* 0x0c */
};
_Static_assert(offsetof(Ref, obj) == 4 && offsetof(Ref, next) == 8 && offsetof(Ref, prev) == 0xc, "Ref");

GAME_FN(0x44b1d0, THISCALL, void, SharedRef_ReleaseReplayEvent, (Ref *self)) {
    Ref *next = self->next;
    if (next != NULL) {
        if (next == self) {
            if (self->obj != NULL) {
                CALL(Mem_Free, (uint32_t)self->obj);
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
