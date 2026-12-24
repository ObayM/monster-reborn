#include "../decomp.h"

/* decrement a refcounted string header, freeing it when the count is 0 or 0xff */
static void RefStr_Dec_541f20(uint32_t p) {
    uint8_t c = FIELD(uint8_t, p - 1, 0);
    if (c == 0 || c == 0xff) {
        CALL_CDECL(0x54a2d0, p - 1);
    } else {
        FIELD(uint8_t, p - 1, 0) = (uint8_t)(c - 1);
    }
}

/* opens a normalized path, then walks a list of 0x10-byte entries, rebuilding and testing each */
GAME_FN(0x541f20, THISCALL, uint32_t, sub_541f20_541f20, (uint32_t self, uint32_t a1, uint32_t a2)) {
    volatile uint32_t A[4];   /* a list node, read again after each store */
    uint32_t out1[4];
    uint32_t out2[4];
    uint32_t r, ok, e, c, esi, edx, t;
    int more;

    r = CALL_CDECL(0x5422c0, (uint32_t)A, a1);
    ok = CALL_THIS(0x5428d0, self, r, a2);
    CALL_THIS(0x402850, (uint32_t)A, 1);
    if (ok == 0) return 0;

    e = CALL_CDECL(0x542140, (uint32_t)A);
    c = FIELD(uint32_t, e, 4);
    A[0] = 0x5db478;
    CALL_THIS(0x45b830, (uint32_t)A);
    if (c == 0) return ok;

    e = CALL_CDECL(0x542140, (uint32_t)A);
    e = FIELD(uint32_t, e, 4);
    esi = FIELD(uint32_t, e, 4);
    A[0] = 0x5db478;
    CALL_THIS(0x45b830, (uint32_t)A);

    for (;;) {
        e = CALL_CDECL(0x542140, (uint32_t)A);
        e = FIELD(uint32_t, e, 4);
        edx = FIELD(uint32_t, e, 8);
        A[0] = 0x5db478;
        more = (esi != edx);
        t = A[2];

        if (t != 0) {
            if (t == (uint32_t)A) {
                if (A[1] != 0) {
                    CALL_THIS(0x543fc0, A[1], 1);
                }
            } else {
                FIELD(uint32_t, t, 0xc) = A[3];
                FIELD(uint32_t, A[3], 8) = A[2];
            }
            A[3] = 0;
            A[2] = 0;
        }
        A[1] = 0;
        A[0] = 0x5da448;
        if (!more) return ok;

        r = CALL_CDECL(0x5443b0, (uint32_t)out1, esi, 0x2f);
        r = CALL_CDECL(0x40eed0, (uint32_t)out2, r, a1);
        ok = CALL_THIS(0x5428d0, self, r, a2);

        if (out2[1] != 0) RefStr_Dec_541f20(out2[1]);
        out2[1] = 0;
        out2[2] = 0;
        out2[3] = 0;

        if (out1[1] != 0) RefStr_Dec_541f20(out1[1]);
        out1[1] = 0;
        out1[2] = 0;
        out1[3] = 0;

        if (ok == 0) return 0;
        esi += 0x10;
    }
}
