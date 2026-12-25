#include "../types/std.h"

/* Lets go of the object: frees it if this was the last sharer, otherwise just unlinks from the ring. */
GAME_FN(0x54daa0, THISCALL, void, SurfaceFactoryRef_Destruct, (SharedRef *self)) {
    SharedRef *next = self->next;
    self->vtbl = ADDR(SurfaceFactoryRef_Vtable);
    if (next != NULL) {
        if (next == self) {
            CALL(Mem_Free, self->obj);
            self->prev = NULL;
            self->next = NULL;
            self->obj = NULL;
            self->vtbl = ADDR(BaseRef_Vtable);
            return;
        }
        next->prev = self->prev;
        self->prev->next = self->next;
        self->prev = NULL;
        self->next = NULL;
    }
    self->obj = NULL;
    self->vtbl = ADDR(BaseRef_Vtable);
}
