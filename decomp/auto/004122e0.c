#include "../types/std.h"

/* SharedRef destructor: leaves the share ring, deleting the object if it was the last holder */
GAME_FN(0x4122e0, THISCALL, void, SharedRef_DestructSceneFactory, (SharedRef *self)) {
    SharedRef *next = self->next;
    self->vtbl = ADDR(SceneFactoryRef_Vtable);
    if (next) {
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
