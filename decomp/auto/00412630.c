#include "../types/std.h"

/* destructor for a shared-reference object; detaches from sharing or deletes its object */
GAME_FN(0x412630, THISCALL, void, SharedRef_DestructGameScreen, (SharedRef *self)) {
    self->vtbl = ADDR(GameScreenRef_Vtable);
    SharedRef *next = self->next;
    if (next != NULL) {
        if (next == self) {
            if (self->obj != NULL) {
                void *obj = self->obj;
                VCALL(obj, 0xc, 1);
            }
        } else {
            next->prev = self->prev;
            self->prev->next = self->next;
        }
        self->prev = NULL;
        self->next = NULL;
    }
    self->obj = NULL;
    self->vtbl = ADDR(BaseRef_Vtable);
}
