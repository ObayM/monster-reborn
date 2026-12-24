#include "../decomp.h"

typedef struct Surface32 {
    uint32_t unknown0; /* 0x00 */
    uint8_t *data;     /* 0x04 */
    int32_t stride;    /* 0x08 */
} Surface32;
_Static_assert(offsetof(Surface32, data) == 4 && offsetof(Surface32, stride) == 8, "Surface32");

typedef struct BlitSetup {
    uint8_t mode;      /* 0x00 */
    uint8_t pad0[3];   /* 0x01 */
    int32_t f04;       /* 0x04 */
    int32_t f08;       /* 0x08 */
    int32_t f0c;       /* 0x0c */
    int32_t f10;       /* 0x10 */
    int32_t f14;       /* 0x14 */
    int32_t f18;       /* 0x18 */
    int32_t f1c;       /* 0x1c */
    int32_t f20;       /* 0x20 */
    int32_t f24;       /* 0x24 */
    int32_t f28;       /* 0x28 */
    int32_t f2c;       /* 0x2c */
    int32_t f30;       /* 0x30 */
    int32_t f34;       /* 0x34 */
    int32_t f38;       /* 0x38 */
    int32_t f3c;       /* 0x3c */
    int32_t f40;       /* 0x40 */
    int32_t f44;       /* 0x44 */
    int32_t f48;       /* 0x48 */
    int32_t f4c;       /* 0x4c */
    int32_t f50;       /* 0x50 */
} BlitSetup;
_Static_assert(sizeof(BlitSetup) == 0x54, "BlitSetup size");
_Static_assert(
    offsetof(BlitSetup, mode) == 0x00 &&
    offsetof(BlitSetup, f04) == 0x04 &&
    offsetof(BlitSetup, f08) == 0x08 &&
    offsetof(BlitSetup, f0c) == 0x0c &&
    offsetof(BlitSetup, f14) == 0x14 &&
    offsetof(BlitSetup, f18) == 0x18 &&
    offsetof(BlitSetup, f1c) == 0x1c &&
    offsetof(BlitSetup, f20) == 0x20 &&
    offsetof(BlitSetup, f34) == 0x34 &&
    offsetof(BlitSetup, f38) == 0x38 &&
    offsetof(BlitSetup, f3c) == 0x3c &&
    offsetof(BlitSetup, f40) == 0x40 &&
    offsetof(BlitSetup, f44) == 0x44 &&
    offsetof(BlitSetup, f48) == 0x48 &&
    offsetof(BlitSetup, f4c) == 0x4c &&
    offsetof(BlitSetup, f50) == 0x50,
    "BlitSetup offsets");

static int32_t sar32_3(int32_t x) {
    uint32_t u = (uint32_t)x;
    if (x < 0) {
        return (int32_t)((u >> 3) | 0xE0000000u);
    }
    return (int32_t)(u >> 3);
}

/* clips/converts a source surface onto a destination surface, zeroing alpha bytes */
GAME_FN(0x4c18e0, CDECLCALL, int, Blit_Convert_4c18e0,
        (uint32_t arg0, Surface32 *src, uint32_t arg2, Surface32 *dst,
         uint32_t arg4, int32_t x, int32_t y,
         const void *rect, const void *size, const void *clip))
{
    BlitSetup setup = {0};

    if (CALL_CDECL(0x547180, dst, src, x, y, &setup, rect, size, clip) != 0)
        return 1;

    int32_t src_stride = src->stride;
    int32_t dst_stride = dst->stride;
    int32_t width = (int32_t)((uint32_t)setup.f1c - (uint32_t)setup.f14);
    int32_t height = (int32_t)((uint32_t)setup.f20 - (uint32_t)setup.f18);

    uint32_t src_off = (uint32_t)setup.f08 * (uint32_t)src_stride;
    src_off += (uint32_t)setup.f04 * 4u;
    uint8_t *src_ptr = (uint8_t *)((uint32_t)src->data + src_off);

    uint32_t dst_off = (uint32_t)setup.f18 * (uint32_t)dst_stride;
    dst_off += (uint32_t)setup.f14 * 4u;
    uint8_t *dst_ptr = (uint8_t *)((uint32_t)dst->data + dst_off);

    if (setup.mode != 0) {
        int32_t chunks = sar32_3(width);
        int32_t rem = (int32_t)((uint32_t)width & 7u);

        int32_t src_row_delta = (int32_t)((uint32_t)src_stride +
            (uint32_t)((int32_t)((uint32_t)setup.f04 - (uint32_t)setup.f0c + (uint32_t)rem)) * 4u);
        int32_t dst_row_delta = (int32_t)((uint32_t)dst_stride +
            (uint32_t)((int32_t)((uint32_t)rem - (uint32_t)width)) * 4u);

        if (height <= 0)
            return 0;

        int32_t h = height;
        do {
            if (chunks > 0) {
                int32_t c = chunks;
                do {
                    int i;
                    for (i = 0; i < 8; i++) {
                        uint8_t b0 = src_ptr[0];
                        uint8_t b1 = src_ptr[1];
                        uint8_t b2 = src_ptr[2];
                        dst_ptr[0] = b0;
                        dst_ptr[1] = b1;
                        dst_ptr[2] = b2;
                        dst_ptr[3] = 0;
                        src_ptr = (uint8_t *)((uint32_t)src_ptr + 4u);
                        dst_ptr = (uint8_t *)((uint32_t)dst_ptr + 4u);
                    }
                    c--;
                } while (c != 0);
            }

            if (rem > 0) {
                uint8_t *s = src_ptr;
                uint8_t *d = dst_ptr;
                int32_t r = rem;
                do {
                    uint8_t b2 = s[2];
                    uint8_t b0 = s[0];
                    uint8_t b1 = s[1];
                    d[0] = b0;
                    d[3] = 0;
                    d[1] = b1;
                    d[2] = b2;
                    s = (uint8_t *)((uint32_t)s + 4u);
                    d = (uint8_t *)((uint32_t)d + 4u);
                    r--;
                } while (r != 0);
            }

            src_ptr = (uint8_t *)((uint32_t)src_ptr + (uint32_t)src_row_delta);
            dst_ptr = (uint8_t *)((uint32_t)dst_ptr + (uint32_t)dst_row_delta);
            h--;
        } while (h != 0);

        return 0;
    } else {
        int32_t src_row_step = (int32_t)((uint32_t)src_stride * (uint32_t)setup.f50);

        if (height <= 0)
            return 0;

        int32_t h = height;
        int32_t row_acc = setup.f44;
        uint8_t *dst_row = dst_ptr;

        do {
            row_acc = (int32_t)((uint32_t)row_acc + (uint32_t)setup.f48);
            if (row_acc >= 0) {
                src_ptr = (uint8_t *)((uint32_t)src_ptr + (uint32_t)src_stride);
                row_acc = (int32_t)((uint32_t)row_acc - (uint32_t)setup.f4c);
            }

            int32_t inner_acc = setup.f34;
            if (width > 0) {
                uint8_t *s = src_ptr;
                uint8_t *d = dst_row;
                int32_t w = width;
                do {
                    inner_acc = (int32_t)((uint32_t)inner_acc + (uint32_t)setup.f38);
                    if (inner_acc >= 0) {
                        s = (uint8_t *)((uint32_t)s + 4u);
                        inner_acc = (int32_t)((uint32_t)inner_acc - (uint32_t)setup.f3c);
                    }

                    uint8_t b1 = s[1];
                    uint8_t b2 = s[2];
                    uint8_t b0 = s[0];
                    d[0] = b0;
                    d[2] = b2;
                    d[1] = b1;
                    d[3] = 0;

                    s = (uint8_t *)((uint32_t)s + (uint32_t)setup.f40 * 4u);
                    d = (uint8_t *)((uint32_t)d + 4u);
                    w--;
                } while (w != 0);
            }

            src_ptr = (uint8_t *)((uint32_t)src_ptr + (uint32_t)src_row_step);
            dst_row = (uint8_t *)((uint32_t)dst_row + (uint32_t)dst_stride);
            h--;
        } while (h != 0);

        return 0;
    }
}
