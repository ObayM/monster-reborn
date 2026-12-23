#include "../decomp.h"

typedef struct BlitSurf_4bc870 {
    uint32_t field_00; /* 0x00 */
    uint8_t *bits;     /* 0x04 */
    int32_t stride;    /* 0x08 */
} BlitSurf_4bc870;

typedef struct BlitSetup_4bc870 {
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
} BlitSetup_4bc870;

_Static_assert(
    offsetof(BlitSurf_4bc870, bits) == 4 &&
    offsetof(BlitSurf_4bc870, stride) == 8,
    "BlitSurf_4bc870");

_Static_assert(
    offsetof(BlitSetup_4bc870, flag) == 0x00 &&
    offsetof(BlitSetup_4bc870, f04) == 0x04 &&
    offsetof(BlitSetup_4bc870, f08) == 0x08 &&
    offsetof(BlitSetup_4bc870, f0c) == 0x0c &&
    offsetof(BlitSetup_4bc870, f14) == 0x14 &&
    offsetof(BlitSetup_4bc870, f18) == 0x18 &&
    offsetof(BlitSetup_4bc870, f1c) == 0x1c &&
    offsetof(BlitSetup_4bc870, f20) == 0x20 &&
    offsetof(BlitSetup_4bc870, f34) == 0x34 &&
    offsetof(BlitSetup_4bc870, f38) == 0x38 &&
    offsetof(BlitSetup_4bc870, f3c) == 0x3c &&
    offsetof(BlitSetup_4bc870, f40) == 0x40 &&
    offsetof(BlitSetup_4bc870, f44) == 0x44 &&
    offsetof(BlitSetup_4bc870, f48) == 0x48 &&
    offsetof(BlitSetup_4bc870, f4c) == 0x4c &&
    offsetof(BlitSetup_4bc870, f50) == 0x50,
    "BlitSetup_4bc870");

static void Blit_PixelA_4bc870(volatile uint8_t *src, volatile uint8_t *dst) {
    uint8_t b0 = src[0];
    uint8_t b1 = src[1];
    uint16_t w = (uint16_t)b0 | ((uint16_t)b1 << 8);
    uint8_t out0 = (uint8_t)(b0 << 3);
    uint8_t out1 = (uint8_t)((w >> 3) & 0xfc);
    uint8_t out2 = (uint8_t)(b1 & 0xf8);
    dst[1] = out1;
    dst[2] = out2;
    dst[0] = out0;
    dst[3] = 0xff;
    uint8_t b2 = src[2];
    dst[3] = (uint8_t)(b2 << 4);
}

static void Blit_PixelB_4bc870(volatile uint8_t *src, volatile uint8_t *dst) {
    uint8_t b0 = src[0];
    uint8_t b1 = src[1];
    uint16_t w = (uint16_t)b0 | ((uint16_t)b1 << 8);
    uint8_t out0 = (uint8_t)(b0 << 3);
    uint8_t out1 = (uint8_t)((w >> 3) & 0xfc);
    uint8_t out2 = (uint8_t)(b1 & 0xf8);
    dst[1] = out1;
    dst[0] = out0;
    dst[2] = out2;
    dst[3] = 0xff;
    uint8_t b2 = src[2];
    dst[3] = (uint8_t)(b2 << 4);
}

static void Blit_PixelC_4bc870(volatile uint8_t *src, volatile uint8_t *dst) {
    uint8_t b0 = src[0];
    uint8_t b1 = src[1];
    uint16_t w = (uint16_t)b0 | ((uint16_t)b1 << 8);
    uint8_t out0 = (uint8_t)(b0 << 3);
    uint8_t out1 = (uint8_t)((w >> 3) & 0xfc);
    uint8_t out2 = (uint8_t)(b1 & 0xf8);
    dst[3] = 0xff;
    dst[1] = out1;
    dst[0] = out0;
    dst[2] = out2;
    uint8_t b2 = src[2];
    dst[3] = (uint8_t)(b2 << 4);
}

/* clips a source surface and converts its pixels into the destination surface */
GAME_FN(0x4bc870, CDECLCALL, uint32_t, Blit_RenderSurface_4bc870,
        (uint32_t param_1, const BlitSurf_4bc870 *param_2, uint32_t param_3,
         const BlitSurf_4bc870 *param_4, uint32_t param_5, int32_t param_6,
         int32_t param_7, const void *param_8, const void *param_9,
         const void *param_10)) {
    (void)param_1;
    (void)param_3;
    (void)param_5;

    BlitSetup_4bc870 setup;
    uint32_t clip_result = CALL_CDECL(0x547180, param_4, param_2, param_6, param_7,
                                      &setup, param_8, param_9, param_10);
    if (clip_result != 0) {
        return 1;
    }

    int32_t src_stride = param_2->stride;
    int32_t dst_stride = param_4->stride;
    int32_t width = (int32_t)((uint32_t)setup.f1c - (uint32_t)setup.f14);
    int32_t height = (int32_t)((uint32_t)setup.f20 - (uint32_t)setup.f18);

    volatile uint8_t *src_ptr = (volatile uint8_t *)(param_2->bits +
        (uint32_t)setup.f08 * (uint32_t)src_stride +
        (uint32_t)setup.f04 * 4u);
    volatile uint8_t *dst_ptr = (volatile uint8_t *)(param_4->bits +
        (uint32_t)setup.f18 * (uint32_t)dst_stride +
        (uint32_t)setup.f14 * 4u);

    if (setup.flag == 0) {
        if (height > 0) {
            uint32_t src_step = (uint32_t)setup.f40 * 4u;
            uint32_t src_row_extra = (uint32_t)src_stride * (uint32_t)setup.f50;
            volatile uint8_t *dst_row = dst_ptr;
            int32_t rows_left = height;
            uint32_t y_acc = (uint32_t)setup.f44;

            do {
                y_acc += (uint32_t)setup.f48;
                if ((int32_t)y_acc >= 0) {
                    src_ptr += src_stride;
                    y_acc -= (uint32_t)setup.f4c;
                }

                volatile uint8_t *saved_src = src_ptr;
                uint32_t x_acc = (uint32_t)setup.f34;

                if (width > 0) {
                    volatile uint8_t *sp = src_ptr;
                    volatile uint8_t *dp = dst_row;
                    int32_t cnt = width;

                    do {
                        x_acc += (uint32_t)setup.f38;
                        if ((int32_t)x_acc >= 0) {
                            sp += 4;
                            x_acc -= (uint32_t)setup.f3c;
                        }
                        Blit_PixelA_4bc870(sp, dp);
                        sp += src_step;
                        dp += 4;
                        cnt--;
                    } while (cnt != 0);
                }

                dst_row += dst_stride;
                src_ptr = saved_src + (int32_t)src_row_extra;
                rows_left--;
            } while (rows_left != 0);
        }
        return 0;
    }

    {
        int32_t rem = (int32_t)((uint32_t)width & 7u);
        int32_t chunks = width >> 3;
        uint32_t src_diff = (uint32_t)setup.f04 - (uint32_t)setup.f0c + (uint32_t)rem;
        uint32_t src_row_delta = (uint32_t)src_stride + src_diff * 4u;
        uint32_t dst_diff = (uint32_t)rem - (uint32_t)width;
        uint32_t dst_row_delta = (uint32_t)dst_stride + dst_diff * 4u;

        if (height <= 0) {
            return 0;
        }

        int32_t rows_left = height;
        do {
            if (chunks > 0) {
                int32_t c = chunks;
                do {
                    Blit_PixelA_4bc870(src_ptr + 0, dst_ptr + 0);
                    Blit_PixelB_4bc870(src_ptr + 4, dst_ptr + 4);
                    Blit_PixelC_4bc870(src_ptr + 8, dst_ptr + 8);
                    Blit_PixelB_4bc870(src_ptr + 12, dst_ptr + 12);
                    Blit_PixelB_4bc870(src_ptr + 16, dst_ptr + 16);
                    Blit_PixelC_4bc870(src_ptr + 20, dst_ptr + 20);
                    Blit_PixelB_4bc870(src_ptr + 24, dst_ptr + 24);
                    Blit_PixelC_4bc870(src_ptr + 28, dst_ptr + 28);
                    src_ptr += 32;
                    dst_ptr += 32;
                    c--;
                } while (c != 0);
            }

            if (rem > 0) {
                volatile uint8_t *rsp = src_ptr;
                volatile uint8_t *rdp = dst_ptr;
                int32_t c = rem;
                do {
                    Blit_PixelA_4bc870(rsp, rdp);
                    rsp += 4;
                    rdp += 4;
                    c--;
                } while (c != 0);
            }

            dst_ptr = dst_ptr + (int32_t)dst_row_delta;
            src_ptr = src_ptr + (int32_t)src_row_delta;
            rows_left--;
        } while (rows_left != 0);

        return 0;
    }
}
