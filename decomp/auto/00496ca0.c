#include "../decomp.h"

static void RefDec_496ca0(uint32_t p) {
    if (p != 0) {
        uint8_t c = *(uint8_t *)(p - 1);
        if (c == 0 || c == 0xff) {
            CALL(Mem_Free, p - 1);
        } else {
            *(uint8_t *)(p - 1) = (uint8_t)(c - 1);
        }
    }
}

/* Packed image, DIB or bitmap file depending on the name and mode. */
GAME_FN(0x496ca0, THISCALL, uint32_t, Canvas_Load, (uint8_t *self, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t flag)) {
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

    CALL(Canvas_Release, self);
    A[0] = 0; A[1] = 0; A[2] = 0; A[3] = 0;
    *(uint8_t *)&A[0] = (uint8_t)flag;
    CALL(String_Tidy, A, 0);
    r = CALL(Path_GetExtension, buf, P);
    CALL(String_AssignSub, A, r, 0, String_NoPosition);
    CALL(String_Tidy, buf, 1);
    CALL(String_MakeLower, A);

    s = (const char *)ADDR(Canvas_YgaExtension);
    len = 0;
    while (s[len] != 0) len++;

    r = CALL(String_CompareSub, A, 0, A[2], ADDR(Canvas_YgaExtension), len);

    if (r == 0) {
        T[0] = (uint8_t)P[0]; T[1] = 0; T[2] = 0; T[3] = 0;
        CALL(String_Tidy, T, 0);
        CALL(String_AssignSub, T, (uint32_t)P, 0, String_NoPosition);
        esi = CALL(Canvas_LoadPacked, self, T[0], T[1], T[2], T[3]);
        if (esi == 0) {
            CALL(Canvas_SetKeyFromPixel, self, 0, 0);
            FIELD(uint8_t, self, 0x64) = 1;
            FIELD(uint8_t, self, 0xad) = 1;
        }
        goto common;
    }

    if (FIELD(uint8_t, self, 0x58) != 0) {
        T[0] = (uint8_t)P[0]; T[1] = 0; T[2] = 0; T[3] = 0;
        CALL(String_Tidy, T, 0);
        CALL(String_AssignSub, T, (uint32_t)P, 0, String_NoPosition);
        esi = CALL(Canvas_LoadIntoDib, self, T[0], T[1], T[2], T[3]);
        if (esi == 0) {
            CALL(Canvas_SetKeyFromPixel, self, 0, 0);
            if ((uint8_t)flag != 0) {
                uint32_t e = CALL(ThreadTable_GetCanvasDisplay) + 0x64;
                uint32_t q = CALL(Canvas_GetDC, self);
                if (CALL(Stub_ReturnZero, e, q) == 0) {
                    uint32_t o = CALL(ThreadTable_GetCanvasDisplay);
                    CALL(Display_TestScreenDC, o);
                }
            }
            FIELD(uint8_t, self, 0x64) = 1;
        }
        goto common;
    }

    CALL(Dib_Construct, X);
    T[0] = 0; T[1] = 0; T[2] = 0; T[3] = 0;
    CALL(String_CopyConstruct, T, (uint32_t)P);
    r = CALL(Dib_Load, X, T[0], T[1], T[2], T[3], 0x20);
    if (r != 0) {
        CALL(Dib_Destruct, X);
        *(uint8_t *)&A[0] = *(uint8_t *)&A[0];
        CALL(String_Tidy, A, 1);
        CALL(String_Tidy, P, 1);
        return 1;
    }
    r = CALL(Dib_GetSize, X, (uint32_t)&dims[0], (uint32_t)&dims[1]);
    if (r != 0) {
        CALL(Dib_Destruct, X);
        CALL(String_Tidy, A, 1);
        CALL(String_Tidy, P, 1);
        return 2;
    }
    CALL(Canvas_Create, self, dims[0], dims[1]);
    if (X[6] == 0) {
        CALL(Dib_Destruct, X);
        RefDec_496ca0(A[1]);
        A[1] = 0; A[2] = 0; A[3] = 0;
        RefDec_496ca0(P[1]);
        return 3;
    }
    if ((uint8_t)flag != 0) {
        uint32_t e = CALL(ThreadTable_GetCanvasDisplay) + 0x64;
        uint32_t q = CALL(Canvas_GetDC, self);
        if (CALL(Stub_ReturnZero, e, q) == 0) {
            uint32_t o = CALL(ThreadTable_GetCanvasDisplay);
            CALL(Display_TestScreenDC, o);
        }
    }
    {
        uint32_t *dst = (uint32_t *)CALL(Canvas_GetPixels, self);
        uint32_t *src = (uint32_t *)X[1];
        uint32_t n = (dims[0] * dims[1]) & 0x3fffffff;
        while (n != 0) {
            *dst++ = *src++;
            n--;
        }
    }
    CALL(Canvas_ClearAlpha, self);
    FIELD(uint8_t, self, 0x64) = 1;
    CALL(Canvas_SetKeyFromPixel, self, 0, 0);
    CALL(Dib_Destruct, X);
    RefDec_496ca0(A[1]);
    A[1] = 0; A[2] = 0; A[3] = 0;
    RefDec_496ca0(P[1]);
    return 0;

common:
    CALL(String_Tidy, A, 1);
    CALL(String_Tidy, P, 1);
    return esi;
}
