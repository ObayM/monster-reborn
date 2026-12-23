#include "../decomp.h"

typedef struct SurfaceView {
    uint32_t pad0;   /* 0x00 */
    uint32_t data;   /* 0x04 */
    int32_t stride;  /* 0x08 */
} SurfaceView;
_Static_assert(offsetof(SurfaceView, data) == 4 && offsetof(SurfaceView, stride) == 8, "SurfaceView");

typedef struct BlitSetup {
    uint8_t flag;        /* 0x00 */
    uint8_t pad00[3];    /* 0x01 */
    int32_t f04;         /* 0x04 */
    int32_t f08;         /* 0x08 */
    int32_t f0c;         /* 0x0c */
    int32_t f10;         /* 0x10 */
    int32_t f14;         /* 0x14 */
    int32_t f18;         /* 0x18 */
    int32_t f1c;         /* 0x1c */
    int32_t f20;         /* 0x20 */
    int32_t f24;         /* 0x24 */
    int32_t f28;         /* 0x28 */
    int32_t f2c;         /* 0x2c */
    int32_t f30;         /* 0x30 */
    int32_t f34;         /* 0x34 */
    int32_t f38;         /* 0x38 */
    int32_t f3c;         /* 0x3c */
    int32_t f40;         /* 0x40 */
    int32_t f44;         /* 0x44 */
    int32_t f48;         /* 0x48 */
    int32_t f4c;         /* 0x4c */
    int32_t f50;         /* 0x50 */
} BlitSetup;
_Static_assert(
    offsetof(BlitSetup, flag) == 0x00 &&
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
    offsetof(BlitSetup, f50) == 0x50 &&
    sizeof(BlitSetup) == 0x54,
    "BlitSetup");

static void BlendPixel_4e49c0(uint32_t dst_addr, uint32_t src_addr) {
    uint8_t *dst = (uint8_t *)dst_addr;
    uint8_t *src = (uint8_t *)src_addr;

    uint32_t b_src = (uint8_t)(src[2] << 4);
    uint32_t b_dst = (uint8_t)(dst[2] << 4);
    uint32_t idx = (b_dst << 8) - b_src;
    uint8_t t = *(uint8_t *)(0xa2eef4u + idx);
    uint32_t sum = (uint32_t)t + b_src;

    dst[2] = (uint8_t)(((uint8_t)sum) >> 4);

    if (sum != 0) {
        int32_t denom = (int32_t)sum;
        uint32_t q1 = (uint32_t)((15 * (int32_t)t) / denom);
        uint16_t dst_word = *(uint16_t *)dst;
        uint32_t q2 = (uint32_t)((15 * (int32_t)b_src) / denom);
        uint16_t src_word = *(uint16_t *)src;

        uint32_t key1 = ((q1 & 0xffu) << 16) + (uint32_t)dst_word;
        uint32_t key2 = ((q2 & 0xffu) << 16) + (uint32_t)src_word;

        uint16_t v1 = *(uint16_t *)(0x62ee04u + key1 * 2u);
        uint16_t v2 = *(uint16_t *)(0x62ee04u + key2 * 2u);
        *(uint16_t *)dst = (uint16_t)(v1 + v2);
    }
}

/* clipped surface blit with per-pixel alpha blending */
GAME_FN(0x4e49c0, CDECLCALL, uint32_t, Blit_BlendClipped_4e49c0,
        (uint32_t p1, uint32_t p2, uint32_t p3, uint32_t p4, uint32_t p5,
         uint32_t p6, uint32_t p7, uint32_t p8, uint32_t p9, uint32_t p10)) {
    BlitSetup setup;
    uint32_t rv = CALL_CDECL(0x547180, p4, p2, p6, p7, (uint32_t)&setup, p8, p9, p10);
    if (rv != 0) {
        return 1;
    }

    SurfaceView *src_surf = (SurfaceView *)p2;
    SurfaceView *dst_surf = (SurfaceView *)p4;
    uint32_t src_data = src_surf->data;
    int32_t src_stride = src_surf->stride;
    uint32_t dst_data = dst_surf->data;
    int32_t dst_stride = dst_surf->stride;

    uint32_t width_u = (uint32_t)setup.f1c - (uint32_t)setup.f14;
    uint32_t height_u = (uint32_t)setup.f20 - (uint32_t)setup.f18;
    int32_t width = (int32_t)width_u;
    int32_t height = (int32_t)height_u;

    uint32_t src_ptr = src_data
        + (uint32_t)setup.f08 * (uint32_t)src_stride
        + (uint32_t)setup.f04 * 4u;
    uint32_t dst_ptr = dst_data
        + (uint32_t)setup.f18 * (uint32_t)dst_stride
        + (uint32_t)setup.f14 * 4u;

    if (setup.flag == 0) {
        uint32_t row_acc = (uint32_t)setup.f44;
        uint32_t row_step = (uint32_t)setup.f48;
        uint32_t row_mod = (uint32_t)setup.f4c;
        uint32_t x_init = (uint32_t)setup.f34;
        uint32_t x_step = (uint32_t)setup.f38;
        uint32_t x_mod = (uint32_t)setup.f3c;
        uint32_t x_src_step = (uint32_t)setup.f40;
        uint32_t row_src_step = (uint32_t)setup.f50;

        uint32_t cur_src = src_ptr;
        uint32_t cur_dst = dst_ptr;

        if (height > 0) {
            int32_t rows = height;
            do {
                row_acc += row_step;
                uint32_t row_src_base = cur_src;
                if ((int32_t)row_acc >= 0) {
                    row_src_base += (uint32_t)src_stride;
                    row_acc -= row_mod;
                }

                if (width > 0) {
                    uint32_t src_col = row_src_base;
                    uint32_t dst_col = cur_dst;
                    uint32_t x_acc = x_init;
                    int32_t cols = width;
                    do {
                        x_acc += x_step;
                        if ((int32_t)x_acc >= 0) {
                            src_col += 4u;
                            x_acc -= x_mod;
                        }
                        BlendPixel_4e49c0(dst_col, src_col);
                        src_col += x_src_step * 4u;
                        dst_col += 4u;
                        cols--;
                    } while (cols != 0);
                }

                cur_dst += (uint32_t)dst_stride;
                cur_src = row_src_base + row_src_step * (uint32_t)src_stride;
                rows--;
            } while (rows != 0);
        }
    } else {
        uint32_t r = width_u & 7u;
        uint32_t chunks_bits = (width_u >> 3) | ((width < 0) ? 0xe0000000u : 0u);
        int32_t chunks = (int32_t)chunks_bits;

        uint32_t src_delta = (uint32_t)src_stride
            + ((uint32_t)setup.f04 - (uint32_t)setup.f0c + r) * 4u;
        uint32_t dst_delta = (uint32_t)dst_stride
            + (r - width_u) * 4u;

        uint32_t cur_src = src_ptr;
        uint32_t cur_dst = dst_ptr;

        if (height > 0) {
            int32_t rows = height;
            do {
                uint32_t src_after = cur_src;
                uint32_t dst_after = cur_dst;

                if (chunks > 0) {
                    int32_t cc = chunks;
                    do {
                        uint32_t d = dst_after;
                        uint32_t s = src_after;

                        CALL_FAST(0x4e50a0, d, d, s);
                        CALL_FAST(0x4e50a0, d + 4u, s + 4u, s + 4u);
                        CALL_FAST(0x4e50a0, d + 8u, s + 4u, s + 8u);

                        BlendPixel_4e49c0(d + 12u, s + 12u);
                        BlendPixel_4e49c0(d + 16u, s + 16u);
                        BlendPixel_4e49c0(d + 20u, s + 20u);
                        BlendPixel_4e49c0(d + 24u, s + 24u);
                        BlendPixel_4e49c0(d + 28u, s + 28u);

                        dst_after += 0x20u;
                        src_after += 0x20u;
                        cc--;
                    } while (cc != 0);
                }

                if (r != 0) {
                    uint32_t d = dst_after;
                    uint32_t s = src_after;
                    uint32_t n = r;
                    do {
                        BlendPixel_4e49c0(d, s);
                        d += 4u;
                        s += 4u;
                        n--;
                    } while (n != 0);
                }

                cur_dst = dst_after + dst_delta;
                cur_src = src_after + src_delta;
                rows--;
            } while (rows != 0);
        }
    }

    return 0;
}
