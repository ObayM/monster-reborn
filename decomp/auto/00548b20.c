#include "../decomp.h"

typedef struct LazyRef LazyRef;
struct LazyRef {
    uint8_t active;   /* 0x00 */
    uint8_t pad[3];   /* 0x01 */
    uint32_t obj;     /* 0x04 */
};
_Static_assert(offsetof(LazyRef, active) == 0 && offsetof(LazyRef, obj) == 4, "LazyRef");

/* Destroys the current lazy object, allocates and constructs a replacement, and marks it active. */
GAME_FN(0x548b20, THISCALL, uint32_t, LazyRef_Reset_548b20, (LazyRef *self)) {
    uint8_t old = self->active;
    self->active = 0;

    if (old != 0) {
        uint32_t obj = self->obj;
        self->obj = 0;
        if (obj != 0) {
            uint32_t vtbl = *(uint32_t *)obj;
            uint32_t dtor = *(uint32_t *)vtbl;
            CALL_THIS(dtor, obj, 1);
        }
    } else {
        self->obj = 0;
    }

    uint32_t mem = CALL_CDECL(0x54a1d0, 0x10);
    uint32_t obj = 0;
    if (mem != 0) {
        obj = CALL_THIS(0x4a63c0, mem);
    }

    self->obj = obj;
    self->active = 1;
    return obj;
}
