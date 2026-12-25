#include "../decomp.h"

typedef struct C54_Obj C54_Obj;
struct C54_Obj {
    uint32_t vtbl;   /* 0x00 */
    uint32_t ptr;    /* 0x04 */
    uint8_t  flag;   /* 0x08 */
};
_Static_assert(offsetof(C54_Obj, ptr) == 4 && offsetof(C54_Obj, flag) == 8, "C54_Obj");

/* destructor, then deletes the object itself when asked to. The element count sits in the
 * four bytes in front of the buffer. */
GAME_FN(0x549e50, THISCALL, void *, NameArray_Delete, (C54_Obj *self, uint32_t flags)) {
    uint32_t data = self->ptr;
    self->vtbl = ADDR(NameArray_Vtable);
    if (data != 0 && self->flag != 0) {
        CALL(Array_DestructEach, data, 0x10, *(uint32_t *)(data - 4), AT_RefString_Tidy);
        CALL(Mem_Free, data - 4);
        self->flag = 0;
    }
    self->ptr = 0;
    if (flags & 1) CALL(Mem_Free, self);
    return self;
}
