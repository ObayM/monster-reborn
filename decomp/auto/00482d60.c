#include "../decomp.h"

typedef struct StrmObj {
    void *vtbl;        /* 0x00 */
    uint32_t ptr;      /* 0x04 */
    uint8_t owns;      /* 0x08 */
} StrmObj;
_Static_assert(offsetof(StrmObj, vtbl) == 0 && offsetof(StrmObj, ptr) == 4 && offsetof(StrmObj, owns) == 8, "StrmObj");

/* releasing destructor: lets go of the buffer, then frees the object if flag bit 0 is set */
GAME_FN(0x482d60, THISCALL, uint32_t *, ByteArray_Delete, (StrmObj *self, uint32_t flags)) {
    uint32_t p = self->ptr;
    self->vtbl = (void *)ADDR(ByteArray_Vtable);
    if (p != 0 && self->owns != 0) {
        CALL(Mem_Free, p);
        self->owns = 0;
    }
    self->ptr = 0;
    if ((flags & 1) != 0) {
        CALL(Mem_Free, (uint32_t)self);
    }
    return (uint32_t *)self;
}
