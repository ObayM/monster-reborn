#include "../decomp.h"

/* scalar deleting destructor: resets vtable, releases global refcount, optionally frees object */
GAME_FN(0x413ec0, THISCALL, uint32_t *, NumberFont_Delete, (uint32_t *self, uint32_t flags)) {
    uint32_t count;

    self[0] = ADDR(NumberFont_Vtable);

    count = NumberFont_Users - 1;
    NumberFont_Users = count;
    if (count == 0) {
        uint32_t obj = (uint32_t)NumberFont_Pictures;
        if (obj != 0) {
            uint32_t vtbl = *(uint32_t *)obj;
            CALL_THIS(*(uint32_t *)(vtbl + 0x34), obj, 1);
            NumberFont_Pictures = (Layout *)(0);
        }
    }

    if ((flags & 1) != 0) {
        CALL(Mem_Free, self);
    }

    return self;
}
