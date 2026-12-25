#include "../types/popup.h"

/* resets the vtables and detaches the shared mouse reference, deleting the mouse if this was its last owner */
GAME_FN(0x484900, THISCALL, void, VolumeSlider_Destruct, (Control *self)) {
    SharedRef *ref = &self->game;

    self->vtbl = ADDR(Control_Vtable);
    ref->vtbl = ADDR(MouseRef_Vtable);

    if (ref->next != NULL) {
        if (ref->next == ref) {
            void *obj = ref->obj;
            if (obj != NULL) {
                uint32_t vtbl = *(uint32_t *)obj;
                CALL_THIS(((uint32_t *)vtbl)[0x24 / 4], obj, 1);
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
