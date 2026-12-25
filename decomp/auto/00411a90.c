#include "../types/std.h"

/* Lets go of the shared reference: unlinks it from its ring and clears the object it held. */
GAME_FN(0x411a90, THISCALL, void, SharedRef_PopScene, (SharedRef *self)) {
    self->vtbl = ADDR(SceneRef_Vtable);
    SharedRef *next = self->next;
    if (next != NULL) {
        if (next != self) {
            SharedRef *prev = self->prev;
            next->prev = prev;
            prev = self->prev;
            next = self->next;
            prev->next = next;
        } else {
            void *obj = self->obj;
            if (obj != NULL) {
                VCALL(obj, 0x1c, 1);
            }
        }
        self->prev = NULL;
        self->next = NULL;
    }
    self->obj = NULL;
    self->vtbl = ADDR(BaseRef_Vtable);
}
