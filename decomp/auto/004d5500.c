#include "../decomp.h"

/* Clips a blit and converts pixels through the game's lookup tables. */
static uint32_t ReadPixel32(const uint8_t *p) {
    return (uint32_t)p[0] | ((uint32_t)p[1] << 8) | ((uint32_t)p[2] << 16) | ((uint32_t)p[3] << 24);
}

static uint32_t LookupRow(uint8_t high, uint32_t table_idx) {
    const uint8_t *t = (const uint8_t *)0xa2ee04;
    int32_t idx = ((int32_t)high << 8) + (int32_t)table_idx;
    return ((uint32_t)t[idx]) << 9;
}

static uint8_t ConvertByte(uint8_t srcb, uint8_t dstb, uint32_t row) {
    const uint8_t *t = (const uint8_t *)0x60ef03;
    int32_t idx = (int32_t)row + (int32_t)srcb - (int32_t)dstb;
    return (uint8_t)(t[idx] + dstb);
}

static void ConvertPixelChunk(uint8_t *dst, const uint8_t *src, uint32_t table_idx) {
    uint32_t row = LookupRow(src[3], table_idx);
    uint8_t d0 = dst[0];
    dst[0] = ConvertByte(src[0], d0, row);
    uint8_t d1 = dst[1];
    dst[1] = ConvertByte(src[1], d1, row);
    uint8_t d2 = dst[2];
    uint8_t n2 = ConvertByte(src[2], d2, row);
    dst[3] = 0;
    dst[2] = n2;
}

static void ConvertPixelTail(uint8_t *dst, const uint8_t *src, uint32_t table_idx) {
    uint32_t row = LookupRow(src[3], table_idx);
    uint8_t d0 = dst[0];
    dst[0] = ConvertByte(src[0], d0, row);
    uint8_t d1 = dst[1];
    dst[1] = ConvertByte(src[1], d1, row);
    uint8_t d2 = dst[2];
    uint8_t n2 = ConvertByte(src[2], d2, row);
    dst[2] = n2;
    dst[3] = 0;
}

GAME_FN(0x4d5500, CDECLCALL, int32_t, Blit_Convert_4d5500,
        (uint32_t unused0, uint8_t *src, uint32_t unused2, uint8_t *dst, uint32_t mask,
         uint32_t table_idx, uint32_t x, uint32_t y, uint32_t src_rect,
         uint32_t size, uint32_t clip_rect))
{
    uint8_t setup[0x54];
    uint32_t r = CALL_CDECL(0x547180, dst, src, x, y, setup, src_rect, size, clip_rect);
    if (r != 0) {
        return 1;
    }

    int32_t srcStride = FIELD(int32_t, src, 8);
    int32_t dstStride = FIELD(int32_t, dst, 8);
    uint8_t *srcBase = FIELD(uint8_t *, src, 4);
    uint8_t *dstBase = FIELD(uint8_t *, dst, 4);

    int32_t f50 = FIELD(int32_t, setup, 0x04);
    int32_t d54 = FIELD(int32_t, setup, 0x08);
    int32_t c60 = FIELD(int32_t, setup, 0x14);
    int32_t b64 = FIELD(int32_t, setup, 0x18);
    int32_t a68 = FIELD(int32_t, setup, 0x1c);
    int32_t e6c = FIELD(int32_t, setup, 0x20);

    int32_t width = a68 - c60;
    int32_t height = e6c - b64;

    uint8_t *srcPtr = srcBase + d54 * srcStride + f50 * 4;
    uint8_t *dstPtr = dstBase + b64 * dstStride + c60 * 4;

    if (setup[0] == 0) {
        int32_t innerInit = FIELD(int32_t, setup, 0x34);
        int32_t innerAdd = FIELD(int32_t, setup, 0x38);
        int32_t innerSub = FIELD(int32_t, setup, 0x3c);
        int32_t innerStep = FIELD(int32_t, setup, 0x40);
        int32_t outerInit = FIELD(int32_t, setup, 0x44);
        int32_t outerAdd = FIELD(int32_t, setup, 0x48);
        int32_t outerSub = FIELD(int32_t, setup, 0x4c);
        int32_t outerStep = FIELD(int32_t, setup, 0x50);

        int32_t innerStep4 = (int32_t)((uint32_t)innerStep * 4u);
        int32_t outerStepStride = (int32_t)((uint32_t)srcStride * (uint32_t)outerStep);

        if (height <= 0) {
            return 0;
        }

        int32_t outerAcc = outerInit;
        int32_t rows = height;
        uint8_t *rowDst = dstPtr;

        while (rows > 0) {
            outerAcc += outerAdd;
            if (outerAcc >= 0) {
                srcPtr += srcStride;
                outerAcc -= outerSub;
            }

            uint8_t *rowSrc = srcPtr;
            int32_t innerAcc = innerInit;

            if (width > 0) {
                uint8_t *srcPix = rowSrc;
                uint8_t *dstPix = rowDst;
                int32_t count = width;

                while (count > 0) {
                    innerAcc += innerAdd;
                    if (innerAcc >= 0) {
                        srcPix += 4;
                        innerAcc -= innerSub;
                    }

                    if (((ReadPixel32(srcPix) ^ mask) & 0xffffffu) != 0) {
                        ConvertPixelChunk(dstPix, srcPix, table_idx);
                    }

                    srcPix += innerStep4;
                    dstPix += 4;
                    count--;
                }
            }

            rowDst += dstStride;
            srcPtr = rowSrc + outerStepStride;
            rows--;
        }
    } else {
        int32_t chunks = width >> 3;
        int32_t rem = (int32_t)((uint32_t)width & 7u);
        int32_t f58 = FIELD(int32_t, setup, 0x0c);

        int32_t srcRowAdj = srcStride + (f50 - f58 + rem) * 4;
        int32_t dstRowAdj = dstStride + (rem - width) * 4;

        if (height <= 0) {
            return 0;
        }

        int32_t rows = height;
        while (rows > 0) {
            uint8_t *s = srcPtr;
            uint8_t *d = dstPtr;
            int32_t ccount = chunks;

            if (ccount > 0) {
                while (ccount > 0) {
                    if (((ReadPixel32(s + 0) ^ mask) & 0xffffffu) != 0) {
                        CALL_THIS(0x4ed8a0, d + 0, s + 0, table_idx);
                    }
                    if (((ReadPixel32(s + 4) ^ mask) & 0xffffffu) != 0) {
                        CALL_THIS(0x4ed8a0, d + 4, s + 4, table_idx);
                    }
                    if (((ReadPixel32(s + 8) ^ mask) & 0xffffffu) != 0) {
                        CALL_THIS(0x4ed8a0, d + 8, s + 8, table_idx);
                    }
                    if (((ReadPixel32(s + 12) ^ mask) & 0xffffffu) != 0) {
                        ConvertPixelChunk(d + 12, s + 12, table_idx);
                    }
                    if (((ReadPixel32(s + 16) ^ mask) & 0xffffffu) != 0) {
                        CALL_THIS(0x4ed8a0, d + 16, s + 16, table_idx);
                    }
                    if (((ReadPixel32(s + 20) ^ mask) & 0xffffffu) != 0) {
                        ConvertPixelChunk(d + 20, s + 20, table_idx);
                    }
                    if (((ReadPixel32(s + 24) ^ mask) & 0xffffffu) != 0) {
                        ConvertPixelChunk(d + 24, s + 24, table_idx);
                    }
                    if (((ReadPixel32(s + 28) ^ mask) & 0xffffffu) != 0) {
                        CALL_THIS(0x4ed8a0, d + 28, s + 28, table_idx);
                    }

                    s += 0x20;
                    d += 0x20;
                    ccount--;
                }
            }

            if (rem > 0) {
                uint8_t *ts = s;
                uint8_t *td = d;
                int32_t tn = rem;

                while (tn > 0) {
                    if (((ReadPixel32(ts) ^ mask) & 0xffffffu) != 0) {
                        ConvertPixelTail(td, ts, table_idx);
                    }
                    ts += 4;
                    td += 4;
                    tn--;
                }
            }

            dstPtr = d + dstRowAdj;
            srcPtr = s + srcRowAdj;
            rows--;
        }
    }

    return 0;
}
