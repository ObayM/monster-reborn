#include "../decomp.h"

typedef struct LazyRef LazyRef;
struct LazyRef {
    uint8_t active;   /* 0x00 */
    uint8_t pad[3];   /* 0x01 */
    uint32_t obj;     /* 0x04 */
};
_Static_assert(offsetof(LazyRef, active) == 0 && offsetof(LazyRef, obj) == 4, "LazyRef");

/* Lets go of the current object if there is one, then builds a fresh DirectInput and marks it active. */
GAME_FN(0x548b20, THISCALL, uint32_t, DirectInput_Recreate, (LazyRef *self)) {
    uint8_t was_active = self->active;
    self->active = 0;

    if (was_active) {
        uint32_t old = self->obj;
        self->obj = 0;
        if (old != 0) {
            uint32_t *vtbl = *(uint32_t **)old;
            CALL_THIS(*(uint32_t *)vtbl, old, 1);
        }
    } else {
        self->obj = 0;
    }

    uint32_t obj = CALL(Mem_Alloc, 0x10);
    if (obj != 0) {
        obj = CALL(DirectInput_Construct, obj);
    }

    self->obj = obj;
    self->active = 1;
    return obj;
}
