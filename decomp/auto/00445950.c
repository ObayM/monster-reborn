#include "../decomp.h"

/* advances an event slot: invokes two virtual callbacks, clears a table entry, then combines results with a timestamp */
GAME_FN(0x445950, THISCALL, uint32_t, Prize_PointAtButton, (uint8_t *self, uint32_t param)) {
    uint32_t idx = param * 2 + 0xd;
    uint8_t *base = *(uint8_t **)(self + 0x4e0);
    uint32_t edi = *(uint32_t *)(base + idx * 8 + 4) + *(uint32_t *)(base + 0x64);

    uint8_t *obj528 = *(uint8_t **)(self + 0x528);
    uint32_t *vt528 = *(uint32_t **)obj528;
    CALL_THIS(vt528[0], obj528, &idx);

    uint8_t *sub = self + 0x4d8;
    uint32_t *vtsub = *(uint32_t **)sub;
    CALL_THIS(vtsub[2], sub, idx, 0xffffffffu);

    *(uint32_t *)(*(uint8_t **)(self + 0x500) + idx * 4) = 0;

    uint8_t *arr = *(uint8_t **)(self + 0x538);
    uint8_t *obj = *(uint8_t **)(arr + idx * 8 + 4);
    uint32_t *vt = *(uint32_t **)obj;
    uint32_t out1 = 0, out2 = 0;
    CALL_THIS(vt[0x38 / 4], obj, &out1, &out2);

    int32_t d = (int32_t)edi;
    uint32_t a = (uint32_t)(d / 1000 + (int32_t)out1 / 2);
    uint32_t b = (uint32_t)(d % 1000 + (int32_t)out2 / 2);
    uint32_t edx_arg = ((int32_t)out2 < 0) ? 0xffffffffu : 0u;
    return CALL(PointerGlide_StartIfKeysUsed, Pointer_Object, edx_arg, a, b);
}
