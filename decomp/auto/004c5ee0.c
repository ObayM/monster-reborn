#include "../decomp.h"

/* Blits a clipped rectangle with a transparent color key, using two different source-stepping modes. */
typedef struct Surface {
    uint32_t unknown; /* 0x00 */
    uint32_t *pixels; /* 0x04 */
    int32_t stride;   /* 0x08 */
} Surface;
_Static_assert(offsetof(Surface, pixels) == 4, "Surface.pixels");
_Static_assert(offsetof(Surface, stride) == 8, "Surface.stride");

typedef struct BlitSetup {
    uint8_t flag;      /* 0x00 */
    uint8_t pad[3];    /* 0x01 */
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
_Static_assert(offsetof(BlitSetup, flag) == 0, "BlitSetup.flag");
_Static_assert(offsetof(BlitSetup, f04) == 0x04, "BlitSetup.f04");
_Static_assert(offsetof(BlitSetup, f08) == 0x08, "BlitSetup.f08");
_Static_assert(offsetof(BlitSetup, f0c) == 0x0c, "BlitSetup.f0c");
_Static_assert(offsetof(BlitSetup, f14) == 0x14, "BlitSetup.f14");
_Static_assert(offsetof(BlitSetup, f18) == 0x18, "BlitSetup.f18");
_Static_assert(offsetof(BlitSetup, f1c) == 0x1c, "BlitSetup.f1c");
_Static_assert(offsetof(BlitSetup, f20) == 0x20, "BlitSetup.f20");
_Static_assert(offsetof(BlitSetup, f34) == 0x34, "BlitSetup.f34");
_Static_assert(offsetof(BlitSetup, f38) == 0x38, "BlitSetup.f38");
_Static_assert(offsetof(BlitSetup, f3c) == 0x3c, "BlitSetup.f3c");
_Static_assert(offsetof(BlitSetup, f40) == 0x40, "BlitSetup.f40");
_Static_assert(offsetof(BlitSetup, f44) == 0x44, "BlitSetup.f44");
_Static_assert(offsetof(BlitSetup, f48) == 0x48, "BlitSetup.f48");
_Static_assert(offsetof(BlitSetup, f4c) == 0x4c, "BlitSetup.f4c");
_Static_assert(offsetof(BlitSetup, f50) == 0x50, "BlitSetup.f50");
_Static_assert(sizeof(BlitSetup) == 0x54, "BlitSetup size");

static int32_t Blit_Sar3_4c5ee0(int32_t v)
{
    uint32_t u = (uint32_t)v;
    if (v < 0) {
        return (int32_t)((u >> 3) | 0xe0000000u);
    }
    return (int32_t)(u >> 3);
}

GAME_FN(0x4c5ee0, CDECLCALL, uint32_t, Blit_CopyKeyed_4c5ee0,
 (uint32_t unused1, const Surface *src, uint32_t unused3, const Surface *dst,
  uint32_t key, int32_t x, int32_t y, const void *src_rect, const void *size,
  const void *clip_rect))
{
    BlitSetup clip;

    if (CALL_CDECL(0x547180, dst, src, x, y, &clip, src_rect, size, clip_rect) != 0) {
        return 1;
    }

    int32_t src_stride = src->stride;
    int32_t dst_stride = dst->stride;
    int32_t width = (int32_t)((uint32_t)clip.f1c - (uint32_t)clip.f14);
    int32_t height = (int32_t)((uint32_t)clip.f20 - (uint32_t)clip.f18);

    uint32_t src_off = (uint32_t)clip.f08 * (uint32_t)src_stride
                     + (uint32_t)clip.f04 * 4u;
    uint32_t dst_off = (uint32_t)clip.f18 * (uint32_t)dst_stride
                     + (uint32_t)clip.f14 * 4u;

    uint8_t *sp = (uint8_t *)src->pixels + src_off;
    uint8_t *dp = (uint8_t *)dst->pixels + dst_off;

    if (clip.flag != 0) {
        int32_t rem = (int32_t)((uint32_t)width & 7u);
        int32_t blocks = Blit_Sar3_4c5ee0(width);

        int32_t src_adj = (int32_t)((uint32_t)clip.f04 - (uint32_t)clip.f0c
                                   + (uint32_t)rem);
        int32_t dst_adj = (int32_t)((uint32_t)rem - (uint32_t)width);
        int32_t src_advance = (int32_t)((uint32_t)src_stride
                                      + (uint32_t)src_adj * 4u);
        int32_t dst_advance = (int32_t)((uint32_t)dst_stride
                                      + (uint32_t)dst_adj * 4u);

        if (height <= 0) {
            return 0;
        }

        int32_t rows = height;
        do {
            int32_t b = blocks;
            if (b > 0) {
                do {
                    int32_t i;
                    for (i = 0; i < 8; ++i) {
                        uint32_t v = *(uint32_t *)(sp + (uint32_t)i * 4u);
                        if (v != key) {
                            *(uint32_t *)(dp + (uint32_t)i * 4u) = v;
                        }
                    }
                    sp += 32;
                    dp += 32;
                    --b;
                } while (b != 0);
            }

            if (rem > 0) {
                int32_t i;
                for (i = 0; i < rem; ++i) {
                    uint32_t v = *(uint32_t *)(sp + (uint32_t)i * 4u);
                    if (v != key) {
                        *(uint32_t *)(dp + (uint32_t)i * 4u) = v;
                    }
                }
            }

            dp += dst_advance;
            sp += src_advance;
            --rows;
        } while (rows != 0);
    } else {
        int32_t v_acc = clip.f44;
        int32_t h_base = clip.f34;
        int32_t h_inc = clip.f38;
        int32_t h_dec = clip.f3c;
        uint32_t src_x_step = (uint32_t)clip.f40 * 4u;
        int32_t v_inc = clip.f48;
        int32_t v_dec = clip.f4c;
        int32_t src_y_extra = (int32_t)((uint32_t)src_stride
                                      * (uint32_t)clip.f50);

        if (height <= 0) {
            return 0;
        }

        int32_t rows = height;
        do {
            v_acc = (int32_t)((uint32_t)v_acc + (uint32_t)v_inc);
            if (v_acc >= 0) {
                sp += src_stride;
                v_acc = (int32_t)((uint32_t)v_acc - (uint32_t)v_dec);
            }

            uint8_t *row_sp = sp;

            if (width > 0) {
                uint8_t *d = dp;
                int32_t h_acc = h_base;
                int32_t count = width;
                do {
                    h_acc = (int32_t)((uint32_t)h_acc + (uint32_t)h_inc);
                    if (h_acc >= 0) {
                        sp += 4;
                        h_acc = (int32_t)((uint32_t)h_acc - (uint32_t)h_dec);
                    }

                    uint32_t v = *(uint32_t *)sp;
                    if (v != key) {
                        *(uint32_t *)d = v;
                    }

                    d += 4;
                    sp += src_x_step;
                    --count;
                } while (count != 0);
            }

            sp = row_sp + src_y_extra;
            dp += dst_stride;
            --rows;
        } while (rows != 0);
    }

    return 0;
}
