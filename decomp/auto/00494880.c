#include "../decomp.h"

typedef struct Obj494880 Obj494880;
struct Obj494880 {
    uint32_t *vtbl; /* 0x00 */
};
_Static_assert(offsetof(Obj494880, vtbl) == 0, "Obj494880");

/* sets the object's vtable, and if the low flag bit is set, deletes it */
GAME_FN(0x494880, THISCALL, Obj494880 *, Obj_ScalarDeletingDtor_494880, (Obj494880 *self, uint32_t flags)) {
    self->vtbl = (uint32_t *)0x5dc13c;
    if (flags & 1) {
        CALL_CDECL(0x54a2d0, (uint32_t)self);
    }
    return self;
}
