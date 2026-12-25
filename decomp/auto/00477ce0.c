#include "../decomp.h"

typedef struct RefObj RefObj;
struct RefObj {
    uint32_t vtbl;   /* 0x00 */
    void *ptr;       /* 0x04 */
    uint8_t owned;   /* 0x08 */
};
_Static_assert(offsetof(RefObj, ptr) == 4 && offsetof(RefObj, owned) == 8, "RefObj");

/* releases the owned object, resets the table pointer, and optionally frees the wrapper itself */
GAME_FN(0x477ce0, THISCALL, uint32_t, AutoArray_DeleteBase, (RefObj *self, uint32_t flags)) {
    void *p = self->ptr;
    self->vtbl = ADDR(AutoArray_BaseVtable);
    if (p != NULL && self->owned != 0) {
        CALL(Mem_Free, p);
        self->owned = 0;
    }
    {
        uint8_t f = (uint8_t)flags;
        self->ptr = NULL;
        if ((f & 1) != 0) {
            CALL(Mem_Free, self);
        }
    }
    return (uint32_t)self;
}
