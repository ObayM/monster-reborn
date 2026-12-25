#include "../types/popup.h"

/* destructor: restores the base vtables and lets go of the shared game reference */
GAME_FN(0x41c2a0, THISCALL, void, Control_Destruct, (Control *self)) {
    SharedRef *ref = &self->game;
    self->vtbl = ADDR(Control_Vtable);
    ref->vtbl = ADDR(MouseRef_Vtable);
    if (ref->next) {
        if (ref->next == ref) {
            if (ref->obj) {
                uint32_t *vtable = *(uint32_t **)ref->obj;
                CALL_THIS(vtable[0x24 / 4], ref->obj, 1);
            }
        } else {
            ref->next->prev = ref->prev;
            ref->prev->next = ref->next;
        }
        ref->prev = NULL;
        ref->next = NULL;
    }
    ref->obj = NULL;
    ref->vtbl = ADDR(BaseRef_Vtable);
}
