#include "../types/std.h"

/* builds a temporary shared ref around param, inserts it into the vector, then releases it */
GAME_FN(0x448c50, THISCALL, void, Vector_PushSharedRef, (uint32_t self, void **param)) {
    SharedRef ref;
    ref.obj = NULL;
    ref.vtbl = ADDR(EffectRef_Vtable);
    ref.prev = NULL;
    ref.next = NULL;
    CALL_THIS(EffectRef_Vtable[1], &ref);
    if (param != NULL) {
        ref.obj = param;
        ref.prev = &ref;
        ref.next = &ref;
    }
    CALL(Vector_InsertEffectRefs, self, FIELD(uint32_t, self, 8), 1, &ref);
    ref.vtbl = ADDR(EffectRef_Vtable);
    if (ref.next != NULL) {
        if (ref.next == &ref) {
            if (ref.obj != NULL) {
                CALL_THIS(((uint32_t *)*(void **)ref.obj)[0], ref.obj, 1);
                return;
            }
        } else {
            ref.next->prev = ref.prev;
            ref.prev->next = ref.next;
        }
    }
}
