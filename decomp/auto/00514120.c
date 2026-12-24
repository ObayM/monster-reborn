#include "../decomp.h"

/* draws a clipped span, mapping 24-bit pixels through the palette/LUT and writing them to the destination surface */
static uint8_t rd8_32(uint32_t addr) {
    return *(const uint8_t *)addr;
}

static uint32_t rd32_32(uint32_t addr) {
    const uint8_t *p = (const uint8_t *)addr;
    return (uint32_t)p[0] |
           ((uint32_t)p[1] << 8) |
           ((uint32_t)p[2] << 16) |
           ((uint32_t)p[3] << 24);
}

static uint8_t lut_byte(uint32_t table_index, uint8_t b) {
    uint32_t addr = 0x00a2ee04u + (table_index << 8) + (uint32_t)b;
    return rd8_32(addr);
}

static void store3_raw(uint32_t *color, uint32_t addr) {
    uint8_t *p = (uint8_t *)color;
    p[0] = rd8_32(addr);
    p[1] = rd8_32(addr + 1u);
    p[2] = rd8_32(addr + 2u);
}

static uint32_t blend24(uint32_t a, uint32_t b) {
    uint32_t t;
    t = ((a ^ b) & 0xfefefeu) + (a & b) * 2u;
    t = (t >> 8) & 0x10101u;
    t = (t + 0x7f7f7fu) ^ 0x7f7f7fu;
    return ((a - t) + b) | t;
}

GAME_FN(0x514120, CDECLCALL, uint32_t, BlitSpan_514120,
        (uint32_t param1, uint32_t param2, uint32_t param3, uint32_t param4,
         uint32_t param5, uint32_t param6, uint32_t param7, uint32_t param8,
         uint32_t param9, uint32_t param10, uint32_t param11)) {
    uint32_t blit[0x15];
    uint32_t src_stride;
    uint32_t dst_stride;
    uint32_t rows_u, cols_u;
    int32_t rows, cols;
    uint32_t src_ptr, dst_ptr;
    uint32_t color;

    (void)param1;
    (void)param3;

    if (CALL_CDECL(0x547180, param4, param2, param7, param8, blit,
                   param9, param10, param11) != 0) {
        return 1;
    }

    src_stride = rd32_32(param2 + 8u);
    dst_stride = rd32_32(param4 + 8u);

    rows_u = FIELD(uint32_t, blit, 0x20) - FIELD(uint32_t, blit, 0x18);
    cols_u = FIELD(uint32_t, blit, 0x1c) - FIELD(uint32_t, blit, 0x14);
    rows = (int32_t)rows_u;
    cols = (int32_t)cols_u;

    src_ptr = rd32_32(param2 + 4u)
            + src_stride * FIELD(uint32_t, blit, 0x08)
            + FIELD(uint32_t, blit, 0x04) * 3u;

    dst_ptr = rd32_32(param4 + 4u)
            + dst_stride * FIELD(uint32_t, blit, 0x18)
            + FIELD(uint32_t, blit, 0x14) * 3u;

    if (FIELD(uint8_t, blit, 0) == 0) {
        uint32_t row_acc;
        uint32_t row_acc_inc;
        uint32_t row_acc_sub;
        uint32_t col_acc_init;
        uint32_t col_acc_inc;
        uint32_t col_acc_sub;
        uint32_t col_src_inc;
        uint32_t row_src_adv;
        uint32_t src;
        uint32_t dst;
        int32_t row_count;

        row_acc = FIELD(uint32_t, blit, 0x44);
        row_acc_inc = FIELD(uint32_t, blit, 0x48);
        row_acc_sub = FIELD(uint32_t, blit, 0x4c);
        col_acc_init = FIELD(uint32_t, blit, 0x34);
        col_acc_inc = FIELD(uint32_t, blit, 0x38);
        col_acc_sub = FIELD(uint32_t, blit, 0x3c);
        col_src_inc = FIELD(uint32_t, blit, 0x40) * 3u;
        row_src_adv = src_stride * FIELD(uint32_t, blit, 0x50);

        if (rows <= 0) {
            return 0;
        }

        src = src_ptr;
        dst = dst_ptr;
        row_count = rows;

        while (row_count != 0) {
            uint32_t saved_src;

            row_acc += row_acc_inc;
            if ((int32_t)row_acc >= 0) {
                src += src_stride;
                row_acc -= row_acc_sub;
            }

            saved_src = src;

            if (cols > 0) {
                uint32_t col_acc = col_acc_init;
                uint32_t cur_dst = dst;
                int32_t n = cols;

                while (n != 0) {
                    col_acc += col_acc_inc;
                    if ((int32_t)col_acc >= 0) {
                        src += 3u;
                        col_acc -= col_acc_sub;
                    }

                    if (((rd32_32(src) ^ param6) & 0xffffffu) != 0) {
                        uint8_t *cp = (uint8_t *)&color;
                        uint8_t c0, c1, c2;

                        store3_raw(&color, src);
                        c0 = cp[0];
                        c1 = cp[1];
                        c2 = cp[2];
                        cp[0] = lut_byte(param5, c0);
                        cp[1] = lut_byte(param5, c1);
                        cp[2] = lut_byte(param5, c2);

                        CALL_THIS(0x4f86a0, cur_dst, &color);
                    }

                    src += col_src_inc;
                    cur_dst += 3u;
                    --n;
                }
            }

            src = saved_src + row_src_adv;
            dst += dst_stride;
            --row_count;
        }
    } else {
        int32_t rem;
        int32_t groups;
        uint32_t row_src_add;
        uint32_t row_dst_add;
        uint32_t cur_src;
        uint32_t cur_dst;
        int32_t rows_left;

        rem = (int32_t)(cols_u & 7u);
        groups = cols >> 3;

        row_src_add = src_stride
                    + 3u * (FIELD(uint32_t, blit, 0x04)
                            - FIELD(uint32_t, blit, 0x0c)
                            + (uint32_t)rem);
        row_dst_add = dst_stride
                    + 3u * ((uint32_t)rem - cols_u);

        if (rows <= 0) {
            return 0;
        }

        cur_src = src_ptr;
        cur_dst = dst_ptr;
        rows_left = rows;

        while (rows_left != 0) {
            if (groups > 0) {
                int32_t gcount = groups;

                while (gcount != 0) {
                    uint32_t gsrc = cur_src;
                    uint32_t gdst = cur_dst;
                    int32_t i;

                    for (i = 0; i < 8; ++i) {
                        uint32_t sa = gsrc + (uint32_t)i * 3u;
                        uint32_t da = gdst + (uint32_t)i * 3u;

                        if (((rd32_32(sa) ^ param6) & 0xffffffu) != 0) {
                            store3_raw(&color, sa);

                            if (i <= 4) {
                                uint8_t *cp = (uint8_t *)&color;
                                uint8_t t0 = lut_byte(param5, cp[0]);
                                uint8_t t1 = lut_byte(param5, cp[1]);
                                uint8_t t2 = lut_byte(param5, cp[2]);

                                CALL_THIS(0x4db580, &color,
                                          (uint32_t)t2, (uint32_t)t1, (uint32_t)t0);
                                CALL_THIS(0x4f86a0, da, &color);
                            } else {
                                CALL_THIS(0x4f7fa0, &color, param5);

                                if (i == 5) {
                                    uint32_t a = color & 0xffffffu;
                                    uint32_t b = rd32_32(da) & 0xffffffu;
                                    uint32_t res = blend24(a, b);

                                    CALL_THIS(0x4f6bb0, da, res);
                                } else {
                                    CALL_THIS(0x4f86a0, da, &color);
                                }
                            }
                        }
                    }

                    cur_src += 24u;
                    cur_dst += 24u;
                    --gcount;
                }
            }

            if (rem > 0) {
                uint32_t base_src = cur_src;
                uint32_t base_dst = cur_dst;
                int32_t j;

                for (j = 0; j < rem; ++j) {
                    uint32_t sa = base_src + (uint32_t)j * 3u;
                    uint32_t da = base_dst + (uint32_t)j * 3u;

                    if (((rd32_32(sa) ^ param6) & 0xffffffu) != 0) {
                        uint32_t a;
                        uint32_t b;
                        uint32_t res;

                        store3_raw(&color, sa);
                        CALL_THIS(0x4f7fa0, &color, param5);

                        a = color & 0xffffffu;
                        b = rd32_32(da) & 0xffffffu;
                        res = blend24(a, b);

                        CALL_THIS(0x4f6bb0, da, res);
                    }
                }
            }

            cur_dst += row_dst_add;
            cur_src += row_src_add;
            --rows_left;
        }
    }

    return 0;
}
