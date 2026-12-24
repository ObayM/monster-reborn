#include "../decomp.h"

typedef struct RefObj RefObj;
struct RefObj {
    uint32_t vtbl;   /* 0x00 */
    void *ptr;       /* 0x04 */
    uint8_t owned;   /* 0x08 */
};
_Static_assert(offsetof(RefObj, ptr) == 4 && offsetof(RefObj, owned) == 8, "RefObj");

/* releases the owned object, resets the table pointer, and optionally frees the wrapper itself */
GAME_FN(0x477ce0, THISCALL, uint32_t, RefObj_Destroy_477ce0, (RefObj *self, uint32_t flags)) {
    void *p = self->ptr;
    self->vtbl = 0x5db83c;
    if (p != NULL && self->owned != 0) {
        CALL_CDECL(0x54a2d0, p);
        self->owned = 0;
    }
    {
        uint8_t f = (uint8_t)flags;
        self->ptr = NULL;
        if ((f & 1) != 0) {
            CALL_CDECL(0x54a2d0, self);
        }
    }
    return (uint32_t)self;
}
