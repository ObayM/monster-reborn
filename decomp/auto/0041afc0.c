#include "../types/card_info.h"

/* lets go of the shared object the reference holds, then puts the reference and its owner back to their base state */
GAME_FN(0x41afc0, THISCALL, void, TextLayoutRef_Destruct, (TextLayoutRef *self)) {
    SharedRef *ref = &self->layout;

    ref->vtbl = ADDR(SharedRef_TextLayoutVtable);

    if (ref->next != 0) {
        if (ref->next == ref) {
            if (ref->obj != 0) {
                uint32_t fn = **(uint32_t **)ref->obj;
                CALL_THIS(fn, ref->obj, 1);
            }
        } else {
            ref->next->prev = ref->prev;
            ref->prev->next = ref->next;
        }
        ref->prev = 0;
        ref->next = 0;
    }

    ref->obj = 0;
    ref->vtbl = ADDR(BaseRef_Vtable);
    self->vtbl = ADDR(TextLayoutRef_BaseVtable);
}
