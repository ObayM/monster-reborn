/* Arrays the game deletes by a shared vtable */
#include "../decomp.h"

typedef struct StrmObj {
    void *vtbl;        /* 0x00 */
    uint32_t ptr;      /* 0x04 */
    uint8_t owns;      /* 0x08 */
} StrmObj;
_Static_assert(offsetof(StrmObj, vtbl) == 0 && offsetof(StrmObj, ptr) == 4 && offsetof(StrmObj, owns) == 8, "StrmObj");

GAME_FN(0x482d10, THISCALL, void, ByteArray_Destruct, (StrmObj *self)) {
    uint32_t p = self->ptr;
    self->vtbl = (void *)ADDR(ByteArray_Vtable);
    if (p != 0 && self->owns != 0) {
        CALL(Mem_Free, p);
        self->owns = 0;
    }
    self->ptr = 0;
}

GAME_DELETE(0x482d40, SharedRef_DeleteKey, SharedRef_DestructKey)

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

/* constructor: installs the vtable and clears the rest */
GAME_FN(0x486000, THISCALL, void, IntArray_Construct, (uint32_t *self)) {
    self[0] = ADDR(IntArray_Vtable);
    self[1] = 0;
    *(uint8_t *)((uint8_t *)self + 8) = 0;
}

/* frees the array's buffer if this object owns it, and the object itself when asked to */
GAME_FN(0x4861d0, THISCALL, uint32_t *, IntArray_Delete, (uint32_t *self, uint32_t flags)) {
    uint32_t items = self[1];
    self[0] = ADDR(IntArray_Vtable);
    if (items != 0 && FIELD(uint8_t, self, 8) != 0) {
        CALL(Mem_Free, items);
        FIELD(uint8_t, self, 8) = 0;
    }
    self[1] = 0;
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return self;
}
