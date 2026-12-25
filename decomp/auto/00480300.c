#include "../decomp.h"

/* handles a block/limit path, updating a local rectangle before invoking a virtual method */
GAME_FN(0x480300, THISCALL, int32_t, NumberFont_DrawDigitFaded,
        (uint8_t *self, uint32_t obj, uint32_t arg2, uint32_t arg3,
         uint32_t arg4, uint32_t arg5, uint32_t arg6))
{
    uint32_t local[4];
    uint32_t base;
    uint32_t eax;
    uint32_t ecxVal;
    uint32_t esi;
    uint32_t product;
    uint32_t callBase;
    uint32_t *vtable;
    uint32_t fn;

    if ((int32_t)arg5 >= 0x100) {
        return (int32_t)CALL(NumberFont_DrawDigit, self, obj, arg2, arg3, arg4, arg6);
    }

    base = *(uint32_t *)(self + 4);
    local[0] = *(uint32_t *)(base + 0x18);
    local[1] = *(uint32_t *)(base + 0x1c);
    local[2] = *(uint32_t *)(base + 0x20);
    local[3] = *(uint32_t *)(base + 0x24);

    eax = CALL(NumberFont_GetDigitWidth, self);
    ecxVal = arg6;
    if (ecxVal == 0) {
        ecxVal = eax;
    }

    esi = arg2 - ecxVal;
    product = eax * arg4;
    local[0] = product;
    local[2] = product + eax;

    callBase = *(uint32_t *)(self + 4);
    vtable = *(uint32_t **)obj;
    fn = *(uint32_t *)((uint8_t *)vtable + 0x80);

    CALL_THIS(fn, obj, callBase, esi, arg3, arg5, 0, (uint32_t)local, 0, 0);
    return (int32_t)esi;
}
