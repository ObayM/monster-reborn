#include "../types/std.h"

/* releases a shared reference: unlinks from the ring or deletes the sole object, then switches vtables.
 * Every access stays volatile so the reads and writes happen exactly once, in this order. */
GAME_FN(0x40ea20, THISCALL, void, SharedRef_DestructImage, (SharedRef *self)) {
    volatile SharedRef *ref = self;
    ref->vtbl = ADDR(ImageRef_Vtable);
    SharedRef *next = ref->next;
    if (next) {
        if (next == self) {
            void *obj = ref->obj;
            if (obj) {
                uint32_t vtbl = *(volatile uint32_t *)obj;
                CALL_THIS(*(volatile uint32_t *)(vtbl + 0x04), obj, 1);
            }
        } else {
            SharedRef *prev = ref->prev;
            next->prev = prev;
            prev = ref->prev;
            next = ref->next;
            prev->next = next;
        }
        ref->prev = NULL;
        ref->next = NULL;
    }
    ref->obj = NULL;
    ref->vtbl = ADDR(BaseRef_Vtable);
}
