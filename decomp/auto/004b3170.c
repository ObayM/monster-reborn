#include "../decomp.h"

typedef uint32_t (__attribute__((cdecl)) *Cdecl10Fn_4b3170)(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t,
                                                             uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);

/* CALL_CDECL is limited to 8 arguments; these cdecl blitters take 10 */
static uint32_t CallCdecl10_4b3170(uint32_t fn, uint32_t p0, uint32_t p1, uint32_t p2, uint32_t p3, uint32_t p4,
                                   uint32_t p5, uint32_t p6, uint32_t p7, uint32_t p8, uint32_t p9) {
    return ((Cdecl10Fn_4b3170)(uintptr_t)fn)(p0, p1, p2, p3, p4, p5, p6, p7, p8, p9);
}

static void Blit_32to16_4b3170(uint32_t fn, uint8_t *self, uint8_t *obj, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6) {
    uint8_t *S = (uint8_t *)FIELD(uint32_t, obj, 8) + 0x2c;
    uint8_t *D = self + 0xc;
    uint32_t out[21];
    uint32_t sPitch, dPitch, sp, dp;
    int32_t width, height;

    if (CALL_CDECL(0x547180, (uint32_t)D, (uint32_t)S, a2, a3, (uint32_t)out, a4, a5, a6) != 0)
        return;

    width = (int32_t)(out[7] - out[5]);
    height = (int32_t)(out[8] - out[6]);
    sPitch = FIELD(uint32_t, S, 8);
    dPitch = FIELD(uint32_t, D, 8);
    sp = out[2] * sPitch + out[1] * 4 + FIELD(uint32_t, S, 4);
    dp = out[6] * dPitch + FIELD(uint32_t, D, 4) + out[5] * 2;

    if (*(uint8_t *)&out[0] != 0) {
        int32_t blocks = width >> 3;
        int32_t rem = width & 7;
        uint32_t sAdv = sPitch + (out[1] - out[3] + (uint32_t)rem) * 4;
        uint32_t dAdv = dPitch + ((uint32_t)rem - (uint32_t)width) * 2;
        int32_t rows;
        if (height <= 0) return;
        rows = height;
        do {
            if (blocks > 0) {
                int32_t n = blocks;
                do {
                    CALL_THIS(fn, dp, sp);
                    CALL_THIS(fn, dp + 2, sp + 4);
                    CALL_THIS(fn, dp + 4, sp + 8);
                    CALL_THIS(fn, dp + 6, sp + 12);
                    CALL_THIS(fn, dp + 8, sp + 16);
                    CALL_THIS(fn, dp + 10, sp + 20);
                    CALL_THIS(fn, dp + 12, sp + 24);
                    CALL_THIS(fn, dp + 14, sp + 28);
                    dp += 16;
                    sp += 32;
                    n--;
                } while (n != 0);
            }
            if (rem > 0) {
                uint32_t d2 = dp, s2 = sp;
                int32_t n = rem;
                do {
                    CALL_THIS(fn, d2, s2);
                    s2 += 4;
                    d2 += 2;
                    n--;
                } while (n != 0);
            }
            dp += dAdv;
            sp += sAdv;
            rows--;
        } while (rows != 0);
    } else {
        int32_t yAcc = (int32_t)out[17];
        uint32_t pixStep = out[16] << 2;
        uint32_t rowAdv = sPitch * out[20];
        int32_t rows;
        if (height <= 0) return;
        rows = height;
        for (;;) {
            uint32_t rowStart;
            yAcc = (int32_t)((uint32_t)yAcc + out[18]);
            if (yAcc >= 0) {
                sp += sPitch;
                yAcc = (int32_t)((uint32_t)yAcc - out[19]);
            }
            rowStart = sp;
            if (width > 0) {
                int32_t xAcc = (int32_t)out[13];
                uint32_t d = dp;
                int32_t n = width;
                do {
                    xAcc = (int32_t)((uint32_t)xAcc + out[14]);
                    if (xAcc >= 0) {
                        sp += 4;
                        xAcc = (int32_t)((uint32_t)xAcc - out[15]);
                    }
                    CALL_THIS(fn, d, sp);
                    sp += pixStep;
                    d += 2;
                    n--;
                } while (n != 0);
            }
            dp += dPitch;
            sp = rowStart + rowAdv;
            rows--;
            if (rows == 0) break;
        }
    }
}

/* Blit this object's surface onto the target surface, dispatching on blit mode at this+0x74 */
GAME_FN(0x4b3170, THISCALL, uint32_t, Blit_DispatchByMode_4b3170, (uint8_t *self, uint8_t *obj, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6)) {
    if (*(uint8_t *)(FIELD(uint32_t, obj, 8) + 0x2c) == 0)
        return 1;
    if (CALL_THIS(0x4ac200, self) != 0)
        return 1;

    switch (FIELD(uint32_t, self, 0x74)) {
    case 3:
        Blit_32to16_4b3170(0x4c77b0, self, obj, a2, a3, a4, a5, a6);
        break;
    case 4:
        Blit_32to16_4b3170(0x4c77f0, self, obj, a2, a3, a4, a5, a6);
        break;
    case 5: {
        uint32_t s = FIELD(uint32_t, obj, 8) + 0x2c;
        uint32_t d = (uint32_t)self + 0xc;
        uint32_t x = (d & 0xff000000u) | ((uint32_t)self & 0x00ffffffu);
        CallCdecl10_4b3170(0x4b89f0, 0, s, x, d, 0, a2, a3, a4, a5, a6);
        break;
    }
    case 6: {
        uint32_t s = FIELD(uint32_t, obj, 8) + 0x2c;
        uint32_t d = (uint32_t)self + 0xc;
        uint32_t x = (d & 0xff000000u) | ((uint32_t)self & 0x00ffffffu);
        CallCdecl10_4b3170(0x4b8d40, 0, s, x, d, 0, a2, a3, a4, a5, a6);
        break;
    }
    case 7: {
        uint32_t s = FIELD(uint32_t, obj, 8) + 0x2c;
        CallCdecl10_4b3170(0x4ba020, 0, s, 0, (uint32_t)self + 0xc, 0, a2, a3, a4, a5, a6);
        break;
    }
    case 8: {
        uint32_t s = FIELD(uint32_t, obj, 8) + 0x2c;
        CallCdecl10_4b3170(0x4c0940, 0, s, 0, (uint32_t)self + 0xc, 0, a2, a3, a4, a5, a6);
        break;
    }
    case 10: {
        uint32_t r = CALL_THIS(((uint32_t *)FIELD(uint32_t, obj, 0))[0x10], obj);
        uint32_t s = FIELD(uint32_t, obj, 8) + 0x2c;
        if ((uint8_t)r != 0)
            CallCdecl10_4b3170(0x4c0d10, 0, s, 0, (uint32_t)self + 0xc, 0, a2, a3, a4, a5, a6);
        else
            CallCdecl10_4b3170(0x4c6870, 0, s, 0, (uint32_t)self + 0xc, 0, a2, a3, a4, a5, a6);
        break;
    }
    case 11: {
        uint32_t r = CALL_THIS(((uint32_t *)FIELD(uint32_t, obj, 0))[0x10], obj);
        uint32_t s = FIELD(uint32_t, obj, 8) + 0x2c;
        if ((uint8_t)r != 0)
            CallCdecl10_4b3170(0x4ad0e0, 0, s, 0, (uint32_t)self + 0xc, 0, a2, a3, a4, a5, a6);
        else
            CallCdecl10_4b3170(0x4c6cb0, 0, s, 0, (uint32_t)self + 0xc, 0, a2, a3, a4, a5, a6);
        break;
    }
    case 12: {
        uint32_t r = CALL_THIS(((uint32_t *)FIELD(uint32_t, obj, 0))[0x10], obj);
        uint32_t s = FIELD(uint32_t, obj, 8) + 0x2c;
        if ((uint8_t)r != 0)
            CallCdecl10_4b3170(0x4ba020, 0, s, 0, (uint32_t)self + 0xc, 0, a2, a3, a4, a5, a6);
        else
            CallCdecl10_4b3170(0x4b9090, 0, s, 0, (uint32_t)self + 0xc, 0, a2, a3, a4, a5, a6);
        break;
    }
    case 13: {
        uint32_t r = CALL_THIS(((uint32_t *)FIELD(uint32_t, obj, 0))[0x10], obj);
        uint32_t s = FIELD(uint32_t, obj, 8) + 0x2c;
        if ((uint8_t)r != 0)
            CallCdecl10_4b3170(0x4ad580, 0, s, 0, (uint32_t)self + 0xc, 0, a2, a3, a4, a5, a6);
        else
            CallCdecl10_4b3170(0x4c70f0, 0, s, 0, (uint32_t)self + 0xc, 0, a2, a3, a4, a5, a6);
        break;
    }
    default:
        break;
    }

    CALL_THIS(0x4ac2b0, self);
    return 0;
}
