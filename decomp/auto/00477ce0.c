#include "../decomp.h"

typedef struct RefObj RefObj;
struct RefObj {
    uint32_t vtbl;   /* 0x00 */
    void *ptr;       /* 0x04 */
    uint8_t owned;   /* 0x08 */
};
_Static_assert(offsetof(RefObj, ptr) == 4 && offsetof(RefObj, owned) == 8, "RefObj");

/* releases the owned object, resets the vtable, and frees the wrapper itself when the delete flag is set */
GAME_FN(0x477ce0, THISCALL, uint32_t, AutoArray_DeleteBase, (RefObj *self, uint32_t flags)) {
    void *obj = self->ptr;
    self->vtbl = ADDR(AutoArray_BaseVtable);
    if (obj != NULL && self->owned != 0) {
        CALL(Mem_Free, obj);
        self->owned = 0;
    }
    self->ptr = NULL;
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return (uint32_t)self;
}
