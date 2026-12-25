#include "../types/std.h"

/* wraps number in a temporary shared reference and inserts it at the end of the vector */
GAME_FN(0x477810, THISCALL, void, Vector_PushNumberRef, (Vector *self, uint32_t number)) {
    SharedRef ref;
    ref.obj = NULL;
    ref.vtbl = (uint32_t)ADDR(NumberRef_Vtable);
    ref.prev = NULL;
    ref.next = NULL;
    CALL_THIS(GAME_VAR(uint32_t, ADDR(NumberRef_Vtable) + 0x4), &ref);
    if (number != 0) {
        ref.obj = (void *)(uintptr_t)number;
        ref.prev = &ref;
        ref.next = &ref;
    }
    CALL(Vector_InsertNumberRefs, self, self->last, 1, (uint8_t *)&ref);
    ref.vtbl = (uint32_t)ADDR(NumberRef_Vtable);
    if (ref.next != NULL) {
        if (ref.next == &ref) {
            CALL(Mem_Free, ref.obj);
            return;
        }
        ref.next->prev = ref.prev;
        ref.prev->next = ref.next;
    }
}
