#include "../types/std.h"

typedef struct RefOwner RefOwner;
struct RefOwner {
    uint32_t vtbl;      /* 0x00 */
    SharedRef ref;      /* 0x04 */
};
_Static_assert(offsetof(RefOwner, ref) == 4, "RefOwner");

/* the destructor body the scroll bar ends in: resets the vtables and lets go of the embedded reference */
GAME_FN(0x41c3b0, THISCALL, void, ScrollBar_DestructCore, (RefOwner *self)) {
    SharedRef *ref = &self->ref;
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
