#include "../decomp.h"

/* invokes methods at vtable 0x10 and 0x14 on the object at self-0xc */
GAME_FN(0x492390, THISCALL, uint32_t, sub_492390, (void *self, uint32_t arg)) {
    void *obj = FIELD(void *, self, -0xc);
    uint32_t *vtbl = *(uint32_t **)obj;
    CALL_THIS(vtbl[4], obj);
    obj = FIELD(void *, self, -0xc);
    vtbl = *(uint32_t **)obj;
    CALL_THIS(vtbl[5], obj, arg);
    return 1;
}
