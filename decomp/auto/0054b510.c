#include "../types/std.h"

/* destructor: restores the vtables, hides the cursor, releases the shared-ref member at +0x14, then the base cleanup */
GAME_FN(0x54b510, THISCALL, uint32_t, SoftCursor_Destruct, (void *self)) {
    FIELD(uint32_t, self, 0) = ADDR(SoftCursor_Vtable);
    CALL(SoftCursor_SetActive, self, 0);

    SharedRef *ref = (SharedRef *)((uint8_t *)self + 0x14);
    ref->vtbl = ADDR(LayerRef_Vtable);
    if (ref->next) {
        if (ref->next == ref) {
            uint32_t *obj = ref->obj;
            if (obj) {
                CALL_THIS(*(uint32_t *)obj[0], obj, 1);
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
    return CALL(OverHook_Destruct, self);
}
