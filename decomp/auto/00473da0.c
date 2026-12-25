#include "../decomp.h"

/* A message with one OK button: success or what is wrong with the deck. */
GAME_FN(0x473da0, THISCALL, uint8_t *, NoticeWindow_Construct,
        (uint8_t *self, uint32_t arg1, uint32_t arg2, uint32_t arg3, uint32_t arg4))
{
    uint32_t byval[4];
    uint8_t *base = (uint8_t *)guest_frame();
    uint8_t *tmp = (uint8_t *)byval;
    uint32_t r1, r2, fbc, idx, obj60, obj70, obj, vptr, fn, arr;
    uint32_t out1, out2, val1;
    int32_t half;

    CALL(Panel_Construct, self);
    CALL(Array_ConstructEach, self + 0xf0, 0xc8u, 1u, AT_Button_Construct, AT_Button_Destruct);

    FIELD(uint32_t, self, 0x00) = ADDR(NoticeWindow_Vtable);
    FIELD(uint32_t, self, 0x9c) = arg1;
    FIELD(uint32_t, self, 0x1bc) = arg2;

    r1 = CALL(String_Construct, base + 0x40,
                   (const char *)(uintptr_t)*(uint32_t *)(uintptr_t)(ADDR(NoticeWindow_Kinds) + (arg2 << 4)),
                   base + 0x60);
    r2 = CALL(String_Construct, base + 0x30, (const char *)STR(0x5eb5e0, "Mege/y/"), base + 0x64);

    CALL(String_Concat, tmp, r2, r1);

    vptr = FIELD(uint32_t, self, 0x10);
    fn = *(uint32_t *)(uintptr_t)vptr;
    CALL_THIS(fn, self + 0x10,
              ((uint32_t *)tmp)[0], ((uint32_t *)tmp)[1],
              ((uint32_t *)tmp)[2], ((uint32_t *)tmp)[3]);

    CALL(String_Tidy, base + 0x30, 1u);
    CALL(String_Tidy, base + 0x40, 1u);

    fbc = FIELD(uint32_t, self, 0xbc);
    FIELD(uint32_t, self, 0x0c) = 0xbbbu;

    obj60 = FIELD(uint32_t, self, 0x60);
    FIELD(uint32_t, base, 0x60) = fbc;
    vptr = *(uint32_t *)(uintptr_t)obj60;
    fn = *(uint32_t *)(uintptr_t)vptr;
    CALL_THIS(fn, (void *)(uintptr_t)obj60, base + 0x60);

    idx = FIELD(uint32_t, base, 0x60);
    vptr = FIELD(uint32_t, self, 0x10);
    fn = *(uint32_t *)(uintptr_t)(vptr + 8u);
    CALL_THIS(fn, self + 0x10, idx, 0xffffffffu);

    arr = FIELD(uint32_t, self, 0x38);
    *(uint32_t *)(uintptr_t)(arr + idx * 4u) = 0u;

    obj70 = FIELD(uint32_t, self, 0x70);
    obj = *(uint32_t *)(uintptr_t)(obj70 + idx * 8u + 4u);

    vptr = *(uint32_t *)(uintptr_t)obj;
    fn = *(uint32_t *)(uintptr_t)(vptr + 0x38u);
    CALL_THIS(fn, (void *)(uintptr_t)obj, base + 0x10, base + 0x14);

    out1 = FIELD(uint32_t, base, 0x10);
    out2 = FIELD(uint32_t, base, 0x14);

    half = (int32_t)out1 / 2;
    val1 = arg3 - (uint32_t)half;
    half = (int32_t)out2 / 2;

    FIELD(uint32_t, self, 0xa0) = val1;
    FIELD(uint32_t, self, 0xa4) = arg4 - (uint32_t)half;

    CALL(NoticeWindow_ShowButtons, self);

    FIELD(uint32_t, self, 0xc0) = 0u;
    FIELD(uint32_t, self, 0xc4) = 1u;

    return self;
}
