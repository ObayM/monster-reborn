#include "../decomp.h"

static void RefDec_496ca0(uint32_t p) {
    if (p != 0) {
        uint8_t c = *(uint8_t *)(p - 1);
        if (c == 0 || c == 0xff) {
            CALL_CDECL(0x54a2d0, p - 1);
        } else {
            *(uint8_t *)(p - 1) = (uint8_t)(c - 1);
        }
    }
}

/* loads an image from a string argument into the object's buffer; returns an error code (0 = ok) */
GAME_FN(0x496ca0, THISCALL, uint32_t, sub_496ca0, (uint8_t *self, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t flag)) {
    uint32_t P[4];
    uint32_t A[4];
    uint32_t T[4];
    uint32_t buf[5];
    uint32_t X[7];
    uint32_t dims[2];
    uint32_t esi;
    uint32_t r;
    const char *s;
    uint32_t len;

    P[0] = a0; P[1] = a1; P[2] = a2; P[3] = a3;

    CALL_THIS(0x497550, self);
    A[0] = 0; A[1] = 0; A[2] = 0; A[3] = 0;
    *(uint8_t *)&A[0] = (uint8_t)flag;
    CALL_THIS(0x402850, A, 0);
    r = CALL_CDECL(0x541a20, buf, P);
    CALL_THIS(0x403f40, A, r, 0, GAME_VAR(uint32_t, 0x5da354));
    CALL_THIS(0x402850, buf, 1);
    CALL_CDECL(0x541e30, A);

    s = (const char *)0x5ec968;
    len = 0;
    while (s[len] != 0) len++;

    r = CALL_THIS(0x4796e0, A, 0, A[2], 0x5ec968, len);

    if (r == 0) {
        T[0] = (uint8_t)P[0]; T[1] = 0; T[2] = 0; T[3] = 0;
        CALL_THIS(0x402850, T, 0);
        CALL_THIS(0x403f40, T, (uint32_t)P, 0, GAME_VAR(uint32_t, 0x5da354));
        esi = CALL_THIS(0x497360, self, T[0], T[1], T[2], T[3]);
        if (esi == 0) {
            CALL_THIS(0x4976c0, self, 0, 0);
            FIELD(uint8_t, self, 0x64) = 1;
            FIELD(uint8_t, self, 0xad) = 1;
        }
        goto common;
    }

    if (FIELD(uint8_t, self, 0x58) != 0) {
        T[0] = (uint8_t)P[0]; T[1] = 0; T[2] = 0; T[3] = 0;
        CALL_THIS(0x402850, T, 0);
        CALL_THIS(0x403f40, T, (uint32_t)P, 0, GAME_VAR(uint32_t, 0x5da354));
        esi = CALL_THIS(0x497080, self, T[0], T[1], T[2], T[3]);
        if (esi == 0) {
            CALL_THIS(0x4976c0, self, 0, 0);
            if ((uint8_t)flag != 0) {
                uint32_t e = CALL_CDECL(0x494620) + 0x64;
                uint32_t q = CALL_THIS(0x496c90, self);
                if (CALL_THIS(0x54d6a0, e, q) == 0) {
                    uint32_t o = CALL_CDECL(0x494620);
                    CALL_THIS(0x4a4b40, o);
                }
            }
            FIELD(uint8_t, self, 0x64) = 1;
        }
        goto common;
    }

    CALL_THIS(0x4a4bd0, X);
    T[0] = 0; T[1] = 0; T[2] = 0; T[3] = 0;
    CALL_THIS(0x448b00, T, (uint32_t)P);
    r = CALL_THIS(0x4a4d60, X, T[0], T[1], T[2], T[3], 0x20);
    if (r != 0) {
        CALL_THIS(0x4a4c10, X);
        *(uint8_t *)&A[0] = *(uint8_t *)&A[0];
        CALL_THIS(0x402850, A, 1);
        CALL_THIS(0x402850, P, 1);
        return 1;
    }
    r = CALL_THIS(0x4a4d30, X, (uint32_t)&dims[0], (uint32_t)&dims[1]);
    if (r != 0) {
        CALL_THIS(0x4a4c10, X);
        CALL_THIS(0x402850, A, 1);
        CALL_THIS(0x402850, P, 1);
        return 2;
    }
    CALL_THIS(0x496ab0, self, dims[0], dims[1]);
    if (X[6] == 0) {
        CALL_THIS(0x4a4c10, X);
        RefDec_496ca0(A[1]);
        A[1] = 0; A[2] = 0; A[3] = 0;
        RefDec_496ca0(P[1]);
        return 3;
    }
    if ((uint8_t)flag != 0) {
        uint32_t e = CALL_CDECL(0x494620) + 0x64;
        uint32_t q = CALL_THIS(0x496c90, self);
        if (CALL_THIS(0x54d6a0, e, q) == 0) {
            uint32_t o = CALL_CDECL(0x494620);
            CALL_THIS(0x4a4b40, o);
        }
    }
    {
        uint32_t *dst = (uint32_t *)CALL_THIS(0x497810, self);
        uint32_t *src = (uint32_t *)X[1];
        uint32_t n = (dims[0] * dims[1]) & 0x3fffffff;
        while (n != 0) {
            *dst++ = *src++;
            n--;
        }
    }
    CALL_THIS(0x497310, self);
    FIELD(uint8_t, self, 0x64) = 1;
    CALL_THIS(0x4976c0, self, 0, 0);
    CALL_THIS(0x4a4c10, X);
    RefDec_496ca0(A[1]);
    A[1] = 0; A[2] = 0; A[3] = 0;
    RefDec_496ca0(P[1]);
    return 0;

common:
    CALL_THIS(0x402850, A, 1);
    CALL_THIS(0x402850, P, 1);
    return esi;
}
