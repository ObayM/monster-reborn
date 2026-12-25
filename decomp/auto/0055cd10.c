#include "../types/std.h"

/* constructs a shared reference: linked is set makes it point to itself as a one-element ring */
GAME_FN(0x55cd10, THISCALL, uint32_t, SceneRef_Construct, (void *self, void *object, uint32_t linked)) {
    SharedRef *ref = self;
    ref->obj = object;
    ref->vtbl = ADDR(SceneRef_Vtable);
    if (linked & 0xff) {
        ref->prev = ref;
        ref->next = ref;
    } else {
        ref->prev = NULL;
        ref->next = NULL;
    }
    return (uint32_t)(uintptr_t)ref;
}
