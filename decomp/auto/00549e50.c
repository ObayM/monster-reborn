#include "../decomp.h"

typedef struct C54_Obj C54_Obj;
struct C54_Obj {
    uint32_t vtbl;   /* 0x00 */
    uint32_t ptr;    /* 0x04 */
    uint8_t  flag;   /* 0x08 */
};
_Static_assert(offsetof(C54_Obj, ptr) == 4 && offsetof(C54_Obj, flag) == 8, "C54_Obj");

/* destructor of an object holding a reference-counted buffer (frees via RefString_Tidy) */
GAME_FN(0x549e50, THISCALL, void *, NameArray_Delete, (C54_Obj *self, uint32_t flags)) {
    uint32_t p = self->ptr;
    self->vtbl = ADDR(NameArray_Vtable);
    if (p != 0 && self->flag != 0) {
        if (p != 0) {
            uint32_t count = *(uint32_t *)(p - 4);
            uint32_t base = p - 4;
            CALL(Array_DestructEach, p, 0x10, count, AT_RefString_Tidy);
            CALL(Mem_Free, base);
        }
        self->flag = 0;
    }
    self->ptr = 0;
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return self;
}
