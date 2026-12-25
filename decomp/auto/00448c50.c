#include "../decomp.h"

typedef struct SharedRefLocal SharedRefLocal;
struct SharedRefLocal {
    void *vtbl;             /* 0x00 */
    void **obj;             /* 0x04 */
    SharedRefLocal *next;   /* 0x08 */
    SharedRefLocal *prev;   /* 0x0c */
};
_Static_assert(offsetof(SharedRefLocal, obj) == 4 && offsetof(SharedRefLocal, next) == 8 && offsetof(SharedRefLocal, prev) == 0xc, "SharedRefLocal");

/* builds a temporary shared ref around param, calls Vector_InsertEffectRefs with it, then releases it */
GAME_FN(0x448c50, THISCALL, void, Vector_PushSharedRef, (uint32_t self, void **param)) {
    SharedRefLocal ref;
    ref.obj = NULL;
    ref.vtbl = (void *)ADDR(SharedRef_EffectVtable);
    ref.prev = NULL;
    ref.next = NULL;
    CALL_THIS(GAME_VAR(uint32_t, 0x5da43c), &ref);
    if (param != NULL) {
        ref.obj = param;
        ref.prev = &ref;
        ref.next = &ref;
    }
    CALL(Vector_InsertEffectRefs, self, FIELD(uint32_t, self, 8), 1, &ref);
    ref.vtbl = (void *)ADDR(SharedRef_EffectVtable);
    if (ref.next != NULL) {
        if (ref.next == &ref) {
            if (ref.obj != NULL) {
                CALL_THIS(((uint32_t *)*ref.obj)[0], ref.obj, 1);
                return;
            }
        } else {
            ref.next->prev = ref.prev;
            ref.prev->next = ref.next;
        }
    }
}
