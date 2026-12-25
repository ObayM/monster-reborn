#include "../types/std.h"

/* inserts a 16-byte temporary built in its argument slots, retags its first word, then destroys or relinks it */
GAME_FN(0x41e990, THISCALL, void, Vector_PushCardView,
    (Vector *self, uint32_t ref_vtbl, uint32_t ref_obj, uint32_t ref_next, uint32_t ref_prev))
{
    volatile SharedRef *ref = STACK_ARGS(SharedRef, 0);

    CALL(Vector_InsertCardViews, self, self->last, 1, (uint32_t)(uintptr_t)ref);
    ref->vtbl = ADDR(CardViewRef_Vtable);

    volatile SharedRef *next = ref->next;
    if (next != NULL) {
        if (next == ref) {
            void *obj = ref->obj;
            if (obj != NULL) {
                uint32_t vtbl = *(volatile uint32_t *)obj;
                CALL_THIS(FIELD(uint32_t, (void *)vtbl, 0), obj, 1);
                return;
            }
        } else {
            next->prev = ref->prev;
            volatile SharedRef *prev = ref->prev;
            prev->next = ref->next;
        }
    }
}
