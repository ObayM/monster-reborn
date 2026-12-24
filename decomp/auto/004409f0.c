#include "../decomp.h"

/* constructs a coin-effect object with its nested subobjects and strings */
GAME_FN(0x4409f0, THISCALL, uint32_t, sub_4409f0, (void *self_, uint32_t arg)) {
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
    CALL_THIS(0x45cf80u, s, 1u);

    FIELD(uint32_t, s, 0x00) = 0x5dac44u;
    FIELD(uint32_t, s, 0x10) = 0u;
    FIELD(uint8_t, s, 0x18) = 0;
    FIELD(uint8_t, s, 0x19) = 0;
    FIELD(uint32_t, s, 0x0c) = 0x700u;
    FIELD(uint32_t, s, 0x14) = 0x100u;

    FIELD(uint8_t, s, 0x34) = (uint8_t)arg;
    CALL_THIS(0x402850u, (void *)(s + 0x34), 0u);
    CALL_THIS(0x43f880u, (void *)(s + 0x48));
    CALL_THIS(0x41ae80u, (void *)(s + 0x5c));

    FIELD(uint32_t, s, 0x00) = 0x5dad30u;
    CALL_THIS(0x487e70u, s, arg, 0u);

    edi = s + 0xe8;
    FIELD(uint32_t, f, 0x4c) = (uint32_t)(uintptr_t)edi;
    CALL_THIS(0x549520u, edi);

    FIELD(uint32_t, edi, 0x00) = 0x5da504u;
    CALL_THIS(0x44c710u, (void *)(edi + 0x5c));

    FIELD(uint32_t, edi, 0x00) = 0x5da4b0u;
    FIELD(uint8_t, edi, 0x6c) = 0;
    FIELD(uint32_t, edi, 0x78) = 0u;
    FIELD(uint32_t, edi, 0x74) = 0u;
    FIELD(uint32_t, edi, 0x70) = 0u;

    dl = FIELD(uint8_t, f, 0x4c);
    FIELD(uint8_t, edi, 0x7c) = dl;
    CALL_THIS(0x402850u, (void *)(edi + 0x7c), 0u);

    FIELD(uint32_t, edi, 0x00) = 0x5da45cu;

    a1 = FIELD(uint32_t, s, 0x2c);
    FIELD(uint32_t, s, 0x00) = 0x5dae18u;
    if ((int32_t)a1 <= 0xc8) {
        a1 = 0xc8u;
    }
    a2 = FIELD(uint32_t, s, 0x30) + 0x32u;
    CALL_THIS(0x488140u, s, a1, a2);

    first_ret = CALL_THIS(0x40e960u, (void *)(f + 0x2c),
                          (const char *)0x5eba6c, (void *)(f + 0x4c));
    second_ret = CALL_THIS(0x40e960u, (void *)(f + 0x1c),
                           (const char *)0x5eb5e0, (void *)(f + 0x13));

    stale = f - 0x10;
    v[0] = FIELD(uint32_t, stale, 0x0);
    v[1] = 0x440b2eu;
    v[2] = 0x5eb5e0u;
    v[3] = (uint32_t)(uintptr_t)(f + 0x13);

    FIELD(uint32_t, f, 0x18) = (uint32_t)(uintptr_t)stale;
    CALL_CDECL(0x40eed0u, (void *)v, second_ret, first_ret);

    vtbl = FIELD(uint32_t, edi, 0x00);
    fn = FIELD(uint32_t, (void *)(uintptr_t)vtbl, 0x00);
    CALL_THIS(fn, edi, v[0], v[1], v[2], v[3]);

    CALL_THIS(0x402850u, (void *)(f + 0x1c), 1u);

    p = FIELD(uint32_t, f, 0x30);
    if (p != 0) {
        uint8_t *ref = (uint8_t *)(uintptr_t)(p - 1);
        c = *ref;
        if (c == 0 || c == 0xff) {
            CALL_CDECL(0x54a2d0u, ref);
        } else {
            *ref = (uint8_t)(c - 1);
        }
    }

    FIELD(uint32_t, s, 0x178) = 0u;
    FIELD(uint32_t, s, 0x174) = 0xffffffffu;

    return (uint32_t)(uintptr_t)s;
}
