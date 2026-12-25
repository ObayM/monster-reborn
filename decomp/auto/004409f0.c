#include "../decomp.h"

/* constructs a coin-effect object with its nested subobjects and strings */
GAME_FN(0x4409f0, THISCALL, uint32_t, CoinDialog_Construct, (void *self_, uint32_t arg)) {
    uint8_t *s = (uint8_t *)self_;
    uint8_t *f = (uint8_t *)guest_frame();
    uint8_t *edi;
    uint8_t *stale;
    uint32_t v[4];
    uint32_t first_ret, second_ret;
    uint32_t a1, a2;
    uint32_t vtbl, fn;
    uint32_t p;
    uint8_t c, dl;

    FIELD(uint32_t, f, 0x14) = (uint32_t)(uintptr_t)s;
    CALL(ScreenObject_Construct, s, 1u);

    FIELD(uint32_t, s, 0x00) = ADDR(Popup_Vtable);
    FIELD(uint32_t, s, 0x10) = 0u;
    FIELD(uint8_t, s, 0x18) = 0;
    FIELD(uint8_t, s, 0x19) = 0;
    FIELD(uint32_t, s, 0x0c) = 0x700u;
    FIELD(uint32_t, s, 0x14) = 0x100u;

    FIELD(uint8_t, s, 0x34) = (uint8_t)arg;
    CALL(String_Tidy, (void *)(s + 0x34), 0u);
    CALL(TextStyle_ConstructHolder, (void *)(s + 0x48));
    CALL(Layout_Construct, (void *)(s + 0x5c));

    FIELD(uint32_t, s, 0x00) = ADDR(Dialog_Vtable);
    CALL(Dialog_LoadText, s, arg, 0u);

    edi = s + 0xe8;
    FIELD(uint32_t, f, 0x4c) = (uint32_t)(uintptr_t)edi;
    CALL(AssetList_Construct, edi);

    FIELD(uint32_t, edi, 0x00) = ADDR(ImageList_BaseVtable);
    CALL(Vector_Construct, (void *)(edi + 0x5c));

    FIELD(uint32_t, edi, 0x00) = ADDR(ImageList_Vtable);
    FIELD(uint8_t, edi, 0x6c) = 0;
    FIELD(uint32_t, edi, 0x78) = 0u;
    FIELD(uint32_t, edi, 0x74) = 0u;
    FIELD(uint32_t, edi, 0x70) = 0u;

    dl = FIELD(uint8_t, f, 0x4c);
    FIELD(uint8_t, edi, 0x7c) = dl;
    CALL(String_Tidy, (void *)(edi + 0x7c), 0u);

    FIELD(uint32_t, edi, 0x00) = ADDR(Layout_Vtable);

    a1 = FIELD(uint32_t, s, 0x2c);
    FIELD(uint32_t, s, 0x00) = ADDR(CoinDialog_Vtable);
    if ((int32_t)a1 <= 0xc8) {
        a1 = 0xc8u;
    }
    a2 = FIELD(uint32_t, s, 0x30) + 0x32u;
    CALL(Dialog_FitSize, s, a1, a2);

    first_ret = CALL(String_Construct, (void *)(f + 0x2c),
                          (const char *)STR(0x5eba6c, "duel/effect/coin.txt"), (void *)(f + 0x4c));
    second_ret = CALL(String_Construct, (void *)(f + 0x1c),
                           (const char *)STR(0x5eb5e0, "Mege/y/"), (void *)(f + 0x13));

    stale = f - 0x10;
    v[0] = FIELD(uint32_t, stale, 0x0);
    v[1] = 0x440b2eu;
    v[2] = STR(0x5eb5e0, "Mege/y/");
    v[3] = (uint32_t)(uintptr_t)(f + 0x13);

    FIELD(uint32_t, f, 0x18) = (uint32_t)(uintptr_t)stale;
    CALL(String_Concat, (void *)v, second_ret, first_ret);

    vtbl = FIELD(uint32_t, edi, 0x00);
    fn = FIELD(uint32_t, (void *)(uintptr_t)vtbl, 0x00);
    CALL_THIS(fn, edi, v[0], v[1], v[2], v[3]);

    CALL(String_Tidy, (void *)(f + 0x1c), 1u);

    p = FIELD(uint32_t, f, 0x30);
    if (p != 0) {
        uint8_t *ref = (uint8_t *)(uintptr_t)(p - 1);
        c = *ref;
        if (c == 0 || c == 0xff) {
            CALL(Mem_Free, ref);
        } else {
            *ref = (uint8_t)(c - 1);
        }
    }

    FIELD(uint32_t, s, 0x178) = 0u;
    FIELD(uint32_t, s, 0x174) = 0xffffffffu;

    return (uint32_t)(uintptr_t)s;
}
