#include "../decomp.h"

/* Creates an object with the given arg, hands it to this->vtable[2] through a temporary shared ref, then releases that ref. */
typedef struct SharedRef SharedRef;
struct SharedRef {
    void **vtbl;      /* 0x00 */
    void **obj;       /* 0x04 */
    SharedRef *next;  /* 0x08 */
    SharedRef *prev;  /* 0x0c */
};
_Static_assert(offsetof(SharedRef, vtbl) == 0 && offsetof(SharedRef, obj) == 4 &&
               offsetof(SharedRef, next) == 8 && offsetof(SharedRef, prev) == 0xc, "SharedRef");

GAME_FN(0x48eb20, THISCALL, uint32_t, Object_CreateAndAttach_48eb20, (void *self, uint32_t arg)) {
    SharedRef ref;
    uint32_t alloc;
    uint32_t obj;

    CALL_THIS(0x496670, (uint8_t *)0x5f3418);

    alloc = CALL_CDECL(0x54a1d0, 0x18u);
    if (alloc != 0) {
        obj = CALL_THIS(0x48e700, (void *)alloc, arg);
    } else {
        obj = 0;
    }

    ref.obj = (void **)obj;
    ref.vtbl = (void **)0x5dbdf8u;
    ref.prev = &ref;
    ref.next = &ref;

    {
        uint32_t *vt = (uint32_t *)*(uint32_t *)self;
        CALL_THIS(vt[2], self, &ref);
    }

    ref.vtbl = (void **)0x5dbdf8u;

    if (ref.next != 0) {
        if (ref.next == &ref) {
            if (ref.obj != 0) {
                uint32_t *ovt = (uint32_t *)*(uint32_t *)ref.obj;
                CALL_THIS(ovt[0], ref.obj, 1);
            }
        } else {
            ref.next->prev = ref.prev;
            ref.prev->next = ref.next;
        }
        ref.prev = 0;
        ref.next = 0;
    }

    ref.obj = 0;
    ref.vtbl = (void **)0x5da448u;

    return CALL_THIS(0x496680, 0x5f3418u);
}
