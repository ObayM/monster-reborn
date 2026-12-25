#include "../types/std.h"

/* releases a reference to a shared object; the last holder deletes it */
GAME_FN(0x482cb0, THISCALL, void, SharedRef_ReleaseKey, (SharedRef *self)) {
    SharedRef *next = self->next;

    if (next == NULL) {
        self->obj = NULL;
        return;
    }

    if (next == self) {
        void *obj = self->obj;
        if (obj != NULL) {
            CALL(NamedEntry_Destruct, obj);
            CALL(Mem_Free, obj);
        }
    } else {
        next->prev = self->prev;
        self->prev->next = self->next;
    }

    self->prev = NULL;
    self->next = NULL;
    self->obj = NULL;
}
