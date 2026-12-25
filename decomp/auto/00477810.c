#include "../decomp.h"

typedef struct SharedRef477810 SharedRef477810;
struct SharedRef477810 {
    void *vtbl;             /* 0x00 */
    uint32_t obj;           /* 0x04 */
    SharedRef477810 *next;  /* 0x08 */
    SharedRef477810 *prev;  /* 0x0c */
};
_Static_assert(offsetof(SharedRef477810, obj) == 4 && offsetof(SharedRef477810, next) == 8 && offsetof(SharedRef477810, prev) == 0xc, "SharedRef477810");

/* builds a temporary shared-ref wrapping param, passes it to Vector_InsertNumberRefs with this->[8], then releases it */
GAME_FN(0x477810, THISCALL, void, Vector_PushNumberRef, (uint32_t self, uint32_t param)) {
    SharedRef477810 ref;
    ref.obj = 0;
    ref.vtbl = (void *)ADDR(NumberRef_Vtable);
    ref.prev = NULL;
    ref.next = NULL;
    CALL_THIS(GAME_VAR(uint32_t, 0x5db9ac), &ref);
    if (param != 0) {
        ref.obj = param;
        ref.prev = &ref;
        ref.next = &ref;
    }
    CALL(Vector_InsertNumberRefs, self, FIELD(uint32_t, self, 8), 1, (uint32_t)&ref);
    ref.vtbl = (void *)ADDR(NumberRef_Vtable);
    if (ref.next != NULL) {
        if (ref.next == &ref) {
            CALL(Mem_Free, ref.obj);
            return;
        }
        ref.next->prev = ref.prev;
        ref.prev->next = ref.next;
    }
}
