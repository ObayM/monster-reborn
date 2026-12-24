#include "../decomp.h"

typedef struct Surface Surface;
struct Surface {
    uint32_t field00; /* 0x00 */
    uint32_t data;    /* 0x04 */
    int32_t stride;   /* 0x08 */
};
_Static_assert(offsetof(Surface, data) == 4 && offsetof(Surface, stride) == 8, "Surface");

typedef struct BlitSetup BlitSetup;
struct BlitSetup {
    uint8_t flag;        /* 0x00 */
    uint8_t pad0[3];     /* 0x01 */
    int32_t f04;         /* 0x04 */
    int32_t f08;         /* 0x08 */
    int32_t f0c;         /* 0x0c */
    int32_t f10;         /* 0x10 */
    int32_t f14;         /* 0x14 */
    int32_t f18;         /* 0x18 */
    int32_t f1c;         /* 0x1c */
    int32_t f20;         /* 0x20 */
    uint8_t pad1[0x10];  /* 0x24 */
    int32_t f34;         /* 0x34 */
    int32_t f38;         /* 0x38 */
    int32_t f3c;         /* 0x3c */
    int32_t f40;         /* 0x40 */
    int32_t f44;         /* 0x44 */
    int32_t f48;         /* 0x48 */
    int32_t f4c;         /* 0x4c */
    int32_t f50;         /* 0x50 */
};
_Static_assert(offsetof(BlitSetup, flag) == 0x00 && offsetof(BlitSetup, f04) == 0x04 &&
               offsetof(BlitSetup, f08) == 0x08 && offsetof(BlitSetup, f0c) == 0x0c &&
               offsetof(BlitSetup, f14) == 0x14 && offsetof(BlitSetup, f18) == 0x18 &&
               offsetof(BlitSetup, f1c) == 0x1c && offsetof(BlitSetup, f20) == 0x20 &&
               offsetof(BlitSetup, f34) == 0x34 && offsetof(BlitSetup, f38) == 0x38 &&
               offsetof(BlitSetup, f3c) == 0x3c && offsetof(BlitSetup, f40) == 0x40 &&
               offsetof(BlitSetup, f44) == 0x44 && offsetof(BlitSetup, f48) == 0x48 &&
               offsetof(BlitSetup, f4c) == 0x4c && offsetof(BlitSetup, f50) == 0x50 &&
               sizeof(BlitSetup) == 0x54, "BlitSetup");

static uint8_t BlitLookupA_4d4ef0(uint32_t pal, uint8_t b3)
{
    return *(const uint8_t *)(uintptr_t)(0x00a2ee04u + pal + ((uint32_t)b3 << 8));
}

static uint8_t BlitLookupB_4d4ef0(uint32_t off, uint8_t sb, uint8_t db)
{
    return *(const uint8_t *)(uintptr_t)(0x0060ef03u + off + (uint32_t)sb - (uint32_t)db);
}

static void BlitInlinePixel_4d4ef0(uint8_t *dst, const uint8_t *src, uint32_t pal)
{
    uint8_t s3 = src[3];
    uint8_t s2 = src[2];
    uint8_t a = BlitLookupA_4d4ef0(pal, s3);
    uint32_t off = (uint32_t)a << 9;

    uint8_t d2 = dst[2];
    uint8_t n2 = BlitLookupB_4d4ef0(off, s2, d2);
    dst[2] = (uint8_t)(n2 + d2);

    uint8_t d1 = dst[1];
    uint8_t s1 = src[1];
    uint8_t n1 = BlitLookupB_4d4ef0(off, s1, d1);
    dst[1] = (uint8_t)(n1 + d1);

    uint8_t d0 = dst[0];
    uint8_t s0 = src[0];
    uint8_t n0 = BlitLookupB_4d4ef0(off, s0, d0);
    dst[3] = 0;
    dst[0] = (uint8_t)(n0 + d0);
}

/* clipped textured-surface span renderer with color-key palette conversion */
GAME_FN(0x4d4ef0, CDECLCALL, uint32_t, Blit_TextureSpan_4d4ef0,
        (uint32_t param1, Surface *src, uint32_t param3, Surface *dst,
         uint32_t color_key, uint32_t pal, int32_t x, int32_t y,
         uint32_t src_rect, uint32_t size, uint32_t clip_rect))
{
    BlitSetup setup;

    if (CALL_CDECL(0x547180, dst, src, x, y, &setup, src_rect, size, clip_rect) != 0)
        return 1;

    int32_t src_stride = src->stride;
    int32_t dst_stride = dst->stride;

    int32_t width = setup.f1c - setup.f14;
    int32_t height = setup.f20 - setup.f18;

    uint32_t src_base = src->data
        + (uint32_t)setup.f08 * (uint32_t)src_stride
        + (uint32_t)setup.f04 * 4u;
    uint32_t dst_base = dst->data
        + (uint32_t)setup.f18 * (uint32_t)dst_stride
        + (uint32_t)setup.f14 * 4u;

    uint8_t *src_ptr = (uint8_t *)(uintptr_t)src_base;
    uint8_t *dst_ptr = (uint8_t *)(uintptr_t)dst_base;

    if (setup.flag == 0) {
        int32_t src_step = (int32_t)((uint32_t)setup.f40 * 4u);
        int32_t src_row_add = (int32_t)((uint32_t)src_stride * (uint32_t)setup.f50);

        if (height <= 0)
            return 0;

        int32_t acc_y = setup.f44;
        uint8_t *src_cur = src_ptr;
        uint8_t *dst_cur_p1 = dst_ptr + 1;
        int32_t rows = height;

        do {
            acc_y = (int32_t)((uint32_t)acc_y + (uint32_t)setup.f48);
            if (acc_y >= 0) {
                src_cur += src_stride;
                acc_y = (int32_t)((uint32_t)acc_y - (uint32_t)setup.f4c);
            }

            uint8_t *saved_src = src_cur;

            if (width > 0) {
                uint8_t *s = src_cur;
                uint8_t *d_p1 = dst_cur_p1;
                int32_t acc_x = setup.f34;
                int32_t cnt = width;

                do {
                    acc_x = (int32_t)((uint32_t)acc_x + (uint32_t)setup.f38);
                    if (acc_x >= 0) {
                        s += 4;
                        acc_x = (int32_t)((uint32_t)acc_x - (uint32_t)setup.f3c);
                    }

                    if (((*(uint32_t *)s ^ color_key) & 0xffffffu) != 0)
                        BlitInlinePixel_4d4ef0(d_p1 - 1, s, pal);

                    s += src_step;
                    d_p1 += 4;
                    cnt--;
                } while (cnt != 0);
            }

            src_cur = saved_src + src_row_add;
            dst_cur_p1 += dst_stride;
            rows--;
        } while (rows != 0);

        return 0;
    } else {
        int32_t full = width >> 3;
        int32_t rem = (int32_t)((uint32_t)width & 7u);

        int32_t src_row_adv = (int32_t)((uint32_t)src_stride
            + (uint32_t)(setup.f04 - setup.f0c + rem) * 4u);
        int32_t dst_row_adv = (int32_t)((uint32_t)dst_stride
            + (uint32_t)(rem - width) * 4u);

        if (height <= 0)
            return 0;

        uint8_t *src_cur = src_ptr;
        uint8_t *dst_cur = dst_ptr;
        int32_t rows = height;

        do {
            if (full > 0) {
                int32_t blocks = full;

                do {
                    uint8_t *s = src_cur;
                    uint8_t *d = dst_cur;

                    if (((*(uint32_t *)(s + 0) ^ color_key) & 0xffffffu) != 0)
                        CALL_THIS(0x4ed810, d + 0, s + 0, pal);
                    if (((*(uint32_t *)(s + 4) ^ color_key) & 0xffffffu) != 0)
                        CALL_THIS(0x4ed810, d + 4, s + 4, pal);
                    if (((*(uint32_t *)(s + 8) ^ color_key) & 0xffffffu) != 0)
                        CALL_THIS(0x4ed810, d + 8, s + 8, pal);
                    if (((*(uint32_t *)(s + 12) ^ color_key) & 0xffffffu) != 0)
                        BlitInlinePixel_4d4ef0(d + 12, s + 12, pal);
                    if (((*(uint32_t *)(s + 16) ^ color_key) & 0xffffffu) != 0)
                        CALL_THIS(0x4ed810, d + 16, s + 16, pal);
                    if (((*(uint32_t *)(s + 20) ^ color_key) & 0xffffffu) != 0)
                        BlitInlinePixel_4d4ef0(d + 20, s + 20, pal);
                    if (((*(uint32_t *)(s + 24) ^ color_key) & 0xffffffu) != 0)
                        BlitInlinePixel_4d4ef0(d + 24, s + 24, pal);
                    if (((*(uint32_t *)(s + 28) ^ color_key) & 0xffffffu) != 0)
                        CALL_THIS(0x4ed810, d + 28, s + 28, pal);

                    src_cur += 0x20;
                    dst_cur += 0x20;
                    blocks--;
                } while (blocks != 0);
            }

            if (rem > 0) {
                uint8_t *s = src_cur;
                uint8_t *d = dst_cur;
                int32_t cnt = rem;

                do {
                    if (((*(uint32_t *)s ^ color_key) & 0xffffffu) != 0)
                        BlitInlinePixel_4d4ef0(d, s, pal);

                    s += 4;
                    d += 4;
                    cnt--;
                } while (cnt != 0);
            }

            dst_cur += dst_row_adv;
            src_cur += src_row_adv;
            rows--;
        } while (rows != 0);

        return 0;
    }
}
