#include "../decomp.h"

/* clears field 0xec, queries two offsets through a virtual subobject, then forwards the adjusted values to PointerGlide_Start */
GAME_FN(0x440170, THISCALL, uint32_t, ChoiceDialog_PointAtButton, (uint8_t *self)) {
    uint32_t *slot_b = (uint32_t *)((uint8_t *)guest_frame() + 4);
    uint32_t *slot_a = (uint32_t *)((uint8_t *)guest_frame() + 8);
    uint32_t obj, vtbl, fn;
    uint32_t base1, base2, val_a, val_b, arg1, arg2, gthis;

    FIELD(uint32_t, self, 0xec) = 0;

    obj = FIELD(uint32_t, self, 0xf8);
    obj = FIELD(uint32_t, obj, 4);
    vtbl = FIELD(uint32_t, obj, 0);
    fn = FIELD(uint32_t, vtbl, 0x10);

    CALL_THIS(fn, obj, (uint32_t)slot_b, (uint32_t)slot_a);

    base1 = FIELD(uint32_t, self, 0x1c);
    base2 = FIELD(uint32_t, self, 0x20);
    val_a = *slot_a;
    val_b = *slot_b;
    arg2 = base2 + val_a;
    gthis = Pointer_Object;
    arg1 = base1 + val_b;

    return CALL(PointerGlide_Start, gthis, arg1, arg2);
}
