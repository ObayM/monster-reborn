#include "../types/surface.h"

/* Blits the 24-bit pixels of the source picture to this surface's 16-bit pixels, converting one pixel at a time through convert */
static void Blit_24To16(uint32_t convert, Surface *self, uint8_t *source, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6) {
    uint8_t *src = (uint8_t *)FIELD(uint32_t, source, 8) + 0x2c;
    uint8_t *dst = &self->ready;
    uint32_t clip[21];
    uint32_t sPitch, dPitch, sp, dp;
    int32_t width, height;

    if (CALL(Blit_ClipSetup, (uint32_t)dst, (uint32_t)src, a2, a3, (uint32_t)clip, a4, a5, a6) != 0)
        return;

    width = (int32_t)(clip[7] - clip[5]);
    height = (int32_t)(clip[8] - clip[6]);
    sPitch = FIELD(uint32_t, src, 8);
    dPitch = FIELD(uint32_t, dst, 8);
    sp = clip[2] * sPitch + clip[1] * 4 + FIELD(uint32_t, src, 4);
    dp = clip[6] * dPitch + FIELD(uint32_t, dst, 4) + clip[5] * 2;

    if (*(uint8_t *)&clip[0] != 0) {
        int32_t blocks = width >> 3;
        int32_t rem = width & 7;
        uint32_t sAdv = sPitch + (clip[1] - clip[3] + (uint32_t)rem) * 4;
        uint32_t dAdv = dPitch + ((uint32_t)rem - (uint32_t)width) * 2;
        int32_t rows;
        if (height <= 0)
            return;
        rows = height;
        do {
            if (blocks > 0) {
                int32_t n = blocks;
                do {
                    CALL_THIS(convert, dp, sp);
                    CALL_THIS(convert, dp + 2, sp + 4);
                    CALL_THIS(convert, dp + 4, sp + 8);
                    CALL_THIS(convert, dp + 6, sp + 12);
                    CALL_THIS(convert, dp + 8, sp + 16);
                    CALL_THIS(convert, dp + 10, sp + 20);
                    CALL_THIS(convert, dp + 12, sp + 24);
                    CALL_THIS(convert, dp + 14, sp + 28);
                    dp += 16;
                    sp += 32;
                    n--;
                } while (n != 0);
            }
            if (rem > 0) {
                uint32_t d2 = dp, s2 = sp;
                int32_t n = rem;
                do {
                    CALL_THIS(convert, d2, s2);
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
        int32_t yAcc = (int32_t)clip[17];
        uint32_t pixStep = clip[16] << 2;
        uint32_t rowAdv = sPitch * clip[20];
        int32_t rows;
        if (height <= 0)
            return;
        rows = height;
        for (;;) {
            uint32_t rowStart;
            yAcc = (int32_t)((uint32_t)yAcc + clip[18]);
            if (yAcc >= 0) {
                sp += sPitch;
                yAcc = (int32_t)((uint32_t)yAcc - clip[19]);
            }
            rowStart = sp;
            if (width > 0) {
                int32_t xAcc = (int32_t)clip[13];
                uint32_t d = dp;
                int32_t n = width;
                do {
                    xAcc = (int32_t)((uint32_t)xAcc + clip[14]);
                    if (xAcc >= 0) {
                        sp += 4;
                        xAcc = (int32_t)((uint32_t)xAcc - clip[15]);
                    }
                    CALL_THIS(convert, d, sp);
                    sp += pixStep;
                    d += 2;
                    n--;
                } while (n != 0);
            }
            dp += dPitch;
            sp = rowStart + rowAdv;
            rows--;
            if (rows == 0)
                break;
        }
    }
}

/* Blit this object's surface onto the target surface, dispatching on blit mode at this+0x74 */
GAME_FN(0x4b3170, THISCALL, uint32_t, Blit_DispatchByMode, (Surface *self, uint8_t *source, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6)) {
    if (*(uint8_t *)(FIELD(uint32_t, source, 8) + 0x2c) == 0)
        return 1;
    if (CALL(Surface_Lock, self) != 0)
        return 1;

    switch (self->format) {
    case PIXELS_565:
        Blit_24To16(AT_Pixel565_From24, self, source, a2, a3, a4, a5, a6);
        break;
    case PIXELS_555:
        Blit_24To16(AT_Pixel555_From24, self, source, a2, a3, a4, a5, a6);
        break;
    case PIXELS_RGB24: {
        uint32_t src = FIELD(uint32_t, source, 8) + 0x2c;
        uint32_t dst = (uint32_t)self + 0xc;
        uint32_t packed = (dst & 0xff000000u) | ((uint32_t)self & 0x00ffffffu);
        CALL(Blit_0x4b89f0, 0, src, packed, dst, 0, a2, a3, a4, a5, a6);
        break;
    }
    case PIXELS_BGR24: {
        uint32_t src = FIELD(uint32_t, source, 8) + 0x2c;
        uint32_t dst = (uint32_t)self + 0xc;
        uint32_t packed = (dst & 0xff000000u) | ((uint32_t)self & 0x00ffffffu);
        CALL(Blit_0x4b8d40, 0, src, packed, dst, 0, a2, a3, a4, a5, a6);
        break;
    }
    case PIXELS_RGB32: {
        uint32_t src = FIELD(uint32_t, source, 8) + 0x2c;
        CALL(Blit_0x4ba020, 0, src, 0, (uint32_t)self + 0xc, 0, a2, a3, a4, a5, a6);
        break;
    }
    case PIXELS_BGR32: {
        uint32_t src = FIELD(uint32_t, source, 8) + 0x2c;
        CALL(Blit_0x4c0940, 0, src, 0, (uint32_t)self + 0xc, 0, a2, a3, a4, a5, a6);
        break;
    }
    case PIXELS_ALPHA565: {
        uint32_t r = VCALL(source, 0x40);
        uint32_t src = FIELD(uint32_t, source, 8) + 0x2c;
        if ((uint8_t)r != 0)
            CALL(Blit_0x4c0d10, 0, src, 0, (uint32_t)self + 0xc, 0, a2, a3, a4, a5, a6);
        else
            CALL(Blit_0x4c6870, 0, src, 0, (uint32_t)self + 0xc, 0, a2, a3, a4, a5, a6);
        break;
    }
    case PIXELS_ALPHA555: {
        uint32_t r = VCALL(source, 0x40);
        uint32_t src = FIELD(uint32_t, source, 8) + 0x2c;
        if ((uint8_t)r != 0)
            CALL(Blit_0x4ad0e0, 0, src, 0, (uint32_t)self + 0xc, 0, a2, a3, a4, a5, a6);
        else
            CALL(Blit_0x4c6cb0, 0, src, 0, (uint32_t)self + 0xc, 0, a2, a3, a4, a5, a6);
        break;
    }
    case PIXELS_RGBA32: {
        uint32_t r = VCALL(source, 0x40);
        uint32_t src = FIELD(uint32_t, source, 8) + 0x2c;
        if ((uint8_t)r != 0)
            CALL(Blit_0x4ba020, 0, src, 0, (uint32_t)self + 0xc, 0, a2, a3, a4, a5, a6);
        else
            CALL(Blit_0x4b9090, 0, src, 0, (uint32_t)self + 0xc, 0, a2, a3, a4, a5, a6);
        break;
    }
    case PIXELS_BGRA32: {
        uint32_t r = VCALL(source, 0x40);
        uint32_t src = FIELD(uint32_t, source, 8) + 0x2c;
        if ((uint8_t)r != 0)
            CALL(Blit_0x4ad580, 0, src, 0, (uint32_t)self + 0xc, 0, a2, a3, a4, a5, a6);
        else
            CALL(Blit_0x4c70f0, 0, src, 0, (uint32_t)self + 0xc, 0, a2, a3, a4, a5, a6);
        break;
    }
    default:
        break;
    }

    CALL(Surface_Unlock, self);
    return 0;
}
