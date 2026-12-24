#include "../decomp.h"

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
    uint8_t *frame = (uint8_t *)guest_frame();
    BlitSetup *clip = (BlitSetup *)(frame + 0x1c);

    if (CALL_CDECL(0x547180, dst, src, x, y, clip, src_rect, size, clip_rect) != 0) {
        return 1;
    }

    int32_t dst_stride = dst->stride;
    int32_t src_stride = src->stride;
    int32_t clip_f14 = clip->f14;
    *(int32_t *)(frame + 0x90) = dst_stride;

    int32_t clip_f08 = clip->f08;
    int32_t clip_f18 = clip->f18;
    int32_t prod_src = clip_f08 * src_stride;
    int32_t clip_f1c = clip->f1c;
    int32_t width = clip_f1c - clip_f14;
    int32_t clip_f20 = clip->f20;
    int32_t height = clip_f20 - clip_f18;
    int32_t prod_dst = clip_f18 * dst_stride;
    *(int32_t *)(frame + 0x94) = prod_src;
    int32_t clip_f04 = clip->f04;
    *(int32_t *)(frame + 0x98) = src_stride;

    uint32_t src_off = (uint32_t)prod_src + (uint32_t)clip_f04 * 4u;
    uint32_t dst_off = (uint32_t)prod_dst + (uint32_t)clip_f14 * 4u;
    uint8_t *src_ptr = (uint8_t *)((uint32_t)src->pixels + src_off);
    uint8_t *dst_ptr = (uint8_t *)((uint32_t)dst->pixels + dst_off);

    if (clip->flag != 0) {
        int32_t blocks = Blit_Sar3_4c5ee0(width);
        int32_t rem = width & 7;
        *(int32_t *)(frame + 0x94) = blocks;
        int32_t clip_f0c = clip->f0c;
        int32_t src_advance = src_stride + (clip_f04 - clip_f0c + rem) * 4;
        int32_t dst_advance = dst_stride + (rem - width) * 4;
        *(int32_t *)(frame + 0x8c) = rem;
        *(int32_t *)(frame + 0x88) = src_advance;
        *(int32_t *)(frame + 0x90) = dst_advance;

        if (height <= 0) {
            return 0;
        }
        *(int32_t *)(frame + 0x98) = height;

        int32_t rows = height;
        do {
            int32_t b = blocks;
            if (b > 0) {
                do {
                    int i;
                    for (i = 0; i < 8; ++i) {
                        uint32_t v = *(uint32_t *)(src_ptr + (uint32_t)i * 4u);
                        if (v != key) {
                            *(uint32_t *)(dst_ptr + (uint32_t)i * 4u) = v;
                        }
                    }
                    src_ptr += 32;
                    dst_ptr += 32;
                    --b;
                } while (b != 0);
            }

            if (rem > 0) {
                int i;
                for (i = 0; i < rem; ++i) {
                    uint32_t v = *(uint32_t *)(src_ptr + (uint32_t)i * 4u);
                    if (v != key) {
                        *(uint32_t *)(dst_ptr + (uint32_t)i * 4u) = v;
                    }
                }
            }

            dst_ptr += dst_advance;
            src_ptr += src_advance;
            --rows;
            *(int32_t *)(frame + 0x98) = rows;
        } while (rows != 0);
    } else {
        int32_t clip_f34 = clip->f34;
        int32_t clip_f38 = clip->f38;
        int32_t clip_f3c = clip->f3c;
        int32_t clip_f40 = clip->f40;
        int32_t clip_f44 = clip->f44;
        int32_t clip_f48 = clip->f48;
        int32_t clip_f4c = clip->f4c;
        int32_t clip_f50 = clip->f50;

        *(int32_t *)(frame + 0x80) = clip_f34;
        *(int32_t *)(frame + 0x88) = clip_f48;
        *(int32_t *)(frame + 0x78) = clip_f4c;
        *(int32_t *)(frame + 0x94) = clip_f44;

        if (height <= 0) {
            return 0;
        }
        *(int32_t *)(frame + 0x8c) = height;

        int32_t src_x_step = clip_f40 * 4;
        int32_t src_y_extra = src_stride * clip_f50;
        int32_t rows = height;
        int32_t v_acc = clip_f44;

        do {
            v_acc += clip_f48;
            *(int32_t *)(frame + 0x94) = v_acc;
            if (v_acc >= 0) {
                src_ptr += src_stride;
                v_acc -= clip_f4c;
                *(int32_t *)(frame + 0x94) = v_acc;
            }

            uint8_t *row_sp = src_ptr;
            if (width > 0) {
                uint8_t *d = dst_ptr;
                int32_t h_acc = clip_f34;
                int32_t count = width;
                do {
                    h_acc += clip_f38;
                    if (h_acc >= 0) {
                        src_ptr += 4;
                        h_acc -= clip_f3c;
                    }
                    uint32_t v = *(uint32_t *)src_ptr;
                    if (v != key) {
                        *(uint32_t *)d = v;
                    }
                    d += 4;
                    src_ptr += src_x_step;
                    --count;
                } while (count != 0);
            }

            src_ptr = row_sp + src_y_extra;
            dst_ptr += dst_stride;
            --rows;
            *(int32_t *)(frame + 0x8c) = rows;
        } while (rows != 0);
    }

    return 0;
}
