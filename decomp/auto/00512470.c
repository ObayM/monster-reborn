#include "../decomp.h"

/* color-keyed scaled blit from a 32-bit source surface to a 24-bit destination */
static int32_t Sar3_512470(int32_t x) {
    uint32_t u = (uint32_t)x >> 3;
    if (x < 0) u |= 0xE0000000u;
    return (int32_t)u;
}

static void DrawTablePixel_512470(uint32_t dst, uint32_t raw, uint32_t pal) {
    uint8_t color[4];
    uint32_t off = pal << 8;
    const uint8_t *tab = (const uint8_t *)0x00a2ee04;
    color[0] = tab[off + (raw & 0xffu)];
    color[1] = tab[off + ((raw >> 8) & 0xffu)];
    color[2] = tab[off + ((raw >> 16) & 0xffu)];
    color[3] = 0xff;
    CALL_THIS(0x500400, (void *)dst, color);
}

static void DrawIndexedPixel_512470(uint32_t dst, uint32_t raw, uint32_t pal) {
    uint8_t color[4];
    uint32_t off = pal << 8;
    const uint8_t *tab = (const uint8_t *)0x00a2ee04;
    color[0] = tab[off + (raw & 0xffu)];
    color[1] = tab[off + ((raw >> 8) & 0xffu)];
    color[2] = tab[off + ((raw >> 16) & 0xffu)];
    CALL_THIS(0x4f8650, color, 0xffu);
    CALL_THIS(0x4f86a0, (void *)dst, color);
}

static void DrawTransformedPixel_512470(uint32_t dst, uint32_t raw, uint32_t pal) {
    uint8_t tmp[4];
    uint8_t color[4];
    tmp[0] = raw & 0xffu;
    tmp[1] = (raw >> 8) & 0xffu;
    tmp[2] = (raw >> 16) & 0xffu;
    tmp[3] = (raw >> 24) & 0xffu;
    CALL_THIS(0x5003c0, tmp, pal);
    color[0] = tmp[0];
    color[1] = tmp[1];
    color[2] = tmp[2];
    CALL_THIS(0x4f8650, color, (uint32_t)tmp[3]);
    CALL_THIS(0x4f86a0, (void *)dst, color);
}

GAME_FN(0x512470, CDECLCALL, uint32_t, Blit_ColorKeyDraw_512470,
        (uint32_t p1, uint8_t *p2, uint32_t p3, uint8_t *p4, uint32_t p5, uint32_t p6,
         uint32_t p7, uint32_t p8, uint32_t p9, uint32_t p10, uint32_t p11))
{
    uint32_t blit_storage[0x15];
    uint8_t *blit = (uint8_t *)blit_storage;

    (void)p1;
    (void)p3;

    if (CALL_CDECL(0x547180, p4, p2, p7, p8, blit, p9, p10, p11) != 0) {
        return 1;
    }

    uint32_t src_stride = FIELD(uint32_t, p2, 8);
    uint32_t dst_stride = FIELD(uint32_t, p4, 8);
    uint32_t src_data = FIELD(uint32_t, p2, 4);
    uint32_t dst_data = FIELD(uint32_t, p4, 4);

    int32_t width = (int32_t)((uint32_t)FIELD(int32_t, blit, 0x1c) -
                              (uint32_t)FIELD(int32_t, blit, 0x14));
    int32_t height = (int32_t)((uint32_t)FIELD(int32_t, blit, 0x20) -
                               (uint32_t)FIELD(int32_t, blit, 0x18));

    uint32_t src_addr = src_data +
                        (uint32_t)FIELD(int32_t, blit, 0x08) * src_stride +
                        (uint32_t)FIELD(int32_t, blit, 0x04) * 4u;
    uint32_t dst_addr = dst_data +
                        (uint32_t)FIELD(int32_t, blit, 0x18) * dst_stride +
                        (uint32_t)FIELD(int32_t, blit, 0x14) * 3u;

    if (FIELD(uint8_t, blit, 0x00) == 0) {
        uint32_t step_src_pixel = (uint32_t)FIELD(int32_t, blit, 0x40) * 4u;
        uint32_t row_src_step = src_stride * (uint32_t)FIELD(int32_t, blit, 0x50);
        uint32_t acc_y = (uint32_t)FIELD(int32_t, blit, 0x44);
        uint32_t step_y = (uint32_t)FIELD(int32_t, blit, 0x48);
        uint32_t wrap_y = (uint32_t)FIELD(int32_t, blit, 0x4c);
        uint32_t acc_x_init = (uint32_t)FIELD(int32_t, blit, 0x34);
        uint32_t step_x = (uint32_t)FIELD(int32_t, blit, 0x38);
        uint32_t wrap_x = (uint32_t)FIELD(int32_t, blit, 0x3c);
        uint32_t cur_src = src_addr;
        uint32_t cur_dst = dst_addr;

        if (height > 0) {
            int32_t rows = height;
            do {
                acc_y += step_y;
                if ((acc_y & 0x80000000u) == 0) {
                    cur_src += src_stride;
                    acc_y -= wrap_y;
                }

                uint32_t row_src = cur_src;
                if (width > 0) {
                    uint32_t dst_pix = cur_dst;
                    uint32_t acc_x = acc_x_init;
                    int32_t w = width;
                    do {
                        acc_x += step_x;
                        if ((acc_x & 0x80000000u) == 0) {
                            cur_src += 4u;
                            acc_x -= wrap_x;
                        }

                        uint32_t raw = *(uint32_t *)cur_src;
                        if (((raw ^ p6) & 0xffffffu) != 0) {
                            DrawIndexedPixel_512470(dst_pix, raw, p5);
                        }

                        dst_pix += 3u;
                        cur_src += step_src_pixel;
                        w--;
                    } while (w != 0);
                }

                cur_dst += dst_stride;
                cur_src = row_src + row_src_step;
                rows--;
            } while (rows != 0);
        }
    } else {
        int32_t groups = Sar3_512470(width);
        int32_t rem = (int32_t)((uint32_t)width & 7u);
        uint32_t local_80 = src_stride +
                            ((uint32_t)FIELD(int32_t, blit, 0x04) -
                             (uint32_t)FIELD(int32_t, blit, 0x0c) +
                             (uint32_t)rem) * 4u;
        uint32_t local_78 = dst_stride +
                            ((uint32_t)rem - (uint32_t)width) * 3u;
        uint32_t cur_src = src_addr;
        uint32_t cur_dst = dst_addr;

        if (height > 0) {
            int32_t rows = height;
            do {
                if (groups > 0) {
                    int32_t g = groups;
                    do {
                        uint32_t raw;

                        raw = *(uint32_t *)cur_src;
                        if (((raw ^ p6) & 0xffffffu) != 0) {
                            DrawTablePixel_512470(cur_dst, raw, p5);
                        }
                        raw = *(uint32_t *)(cur_src + 4u);
                        if (((raw ^ p6) & 0xffffffu) != 0) {
                            DrawTablePixel_512470(cur_dst + 3u, raw, p5);
                        }
                        raw = *(uint32_t *)(cur_src + 8u);
                        if (((raw ^ p6) & 0xffffffu) != 0) {
                            DrawTablePixel_512470(cur_dst + 6u, raw, p5);
                        }
                        raw = *(uint32_t *)(cur_src + 12u);
                        if (((raw ^ p6) & 0xffffffu) != 0) {
                            DrawTablePixel_512470(cur_dst + 9u, raw, p5);
                        }
                        raw = *(uint32_t *)(cur_src + 16u);
                        if (((raw ^ p6) & 0xffffffu) != 0) {
                            DrawTablePixel_512470(cur_dst + 12u, raw, p5);
                        }
                        raw = *(uint32_t *)(cur_src + 20u);
                        if (((raw ^ p6) & 0xffffffu) != 0) {
                            DrawTransformedPixel_512470(cur_dst + 15u, raw, p5);
                        }
                        raw = *(uint32_t *)(cur_src + 24u);
                        if (((raw ^ p6) & 0xffffffu) != 0) {
                            DrawTransformedPixel_512470(cur_dst + 18u, raw, p5);
                        }
                        raw = *(uint32_t *)(cur_src + 28u);
                        if (((raw ^ p6) & 0xffffffu) != 0) {
                            DrawTransformedPixel_512470(cur_dst + 21u, raw, p5);
                        }

                        cur_dst += 0x18u;
                        cur_src += 0x20u;
                        g--;
                    } while (g != 0);
                }

                if (rem > 0) {
                    uint32_t tmp_src = cur_src;
                    uint32_t tmp_dst = cur_dst;
                    int32_t cnt = rem;
                    do {
                        uint32_t raw = *(uint32_t *)tmp_src;
                        if (((raw ^ p6) & 0xffffffu) != 0) {
                            DrawTransformedPixel_512470(tmp_dst, raw, p5);
                        }
                        tmp_src += 4u;
                        tmp_dst += 3u;
                        cnt--;
                    } while (cnt != 0);
                }

                cur_dst += local_78;
                cur_src += local_80;
                rows--;
            } while (rows != 0);
        }
    }

    return 0;
}
