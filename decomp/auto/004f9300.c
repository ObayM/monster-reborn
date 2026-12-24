#include "../decomp.h"

typedef struct Surface {
    uint32_t v00;    /* 0x00 */
    uint32_t data;   /* 0x04 */
    int32_t stride;  /* 0x08 */
} Surface;
_Static_assert(offsetof(Surface, data) == 4 && offsetof(Surface, stride) == 8, "Surface");

static int32_t Sar32(int32_t v, int n) {
    uint32_t r;
    if (n <= 0) return v;
    r = (uint32_t)v >> n;
    if (v < 0) r |= 0xFFFFFFFFu << (32 - n);
    return (int32_t)r;
}

static int16_t Sar16(int16_t v, int n) {
    uint16_t r;
    if (n <= 0) return v;
    r = (uint16_t)((uint16_t)v >> n);
    if (v < 0) r = (uint16_t)(r | (uint16_t)(0xFFFFu << (16 - n)));
    return (int16_t)r;
}

static uint16_t Blend16(uint16_t a, uint16_t b) {
    uint32_t t;
    uint32_t r;
    t = ((((uint32_t)(a ^ b)) >> 1) & 0x7befu) + (uint32_t)(a & b);
    t &= 0x8410u;
    t = (uint16_t)(t + 0x3df0u);
    t = (uint16_t)Sar16((int16_t)t, 5);
    t &= 0xfbffu;
    t = (t + 0x200u) ^ 0x3efu;
    r = ((uint32_t)a - t + (uint32_t)b) & 0xffffu;
    r |= (t & 0xffffu);
    return (uint16_t)r;
}

static uint32_t Blend32(uint32_t a, uint32_t b) {
    uint32_t t;
    t = (((a ^ b) >> 1) & 0x7bef7befu) + (a & b);
    t &= 0x84108410u;
    t += 0x3df7bdf0u;
    t = (uint32_t)Sar32((int32_t)t, 5);
    t &= 0xfbff7bffu;
    t = (t + 0x02004200u) ^ 0x03ef7befu;
    return (a - t + b) | t;
}

static uint16_t LoadU16(uint32_t addr) {
    return *(const uint16_t *)addr;
}

static void StoreU16(uint32_t addr, uint16_t v) {
    *(uint16_t *)addr = v;
}

static uint32_t LoadU32(uint32_t addr) {
    return *(const uint32_t *)addr;
}

static void StoreU32(uint32_t addr, uint32_t v) {
    *(uint32_t *)addr = v;
}

/* blends a clipped source surface into the destination with two pixel-processing paths */
GAME_FN(0x4f9300, CDECLCALL, int32_t, Blit_Blend_4f9300,
        (uint32_t p1, Surface *src, uint32_t p3, Surface *dst,
         uint32_t p5, uint32_t p6, uint32_t p7, uint32_t p8,
         int32_t x, int32_t y, const void *src_rect,
         const void *size, const void *clip_rect))
{
    uint8_t setup[0x54] = {0};
    uint32_t rv;
    int32_t dst_stride;
    int32_t src_stride;
    int32_t v04, v08, v0c, v14, v18, v1c, v20;
    int32_t diff, v04_minus_v0c;
    int32_t src_row_adj, dst_row_adj;
    int32_t outer_count;
    uint32_t src_addr, dst_addr;

    rv = CALL_CDECL(0x547180, dst, src, x, y, setup, src_rect, size, clip_rect);
    if (rv != 0) {
        return 1;
    }

    dst_stride = dst->stride;
    src_stride = src->stride;

    v04 = FIELD(int32_t, setup, 0x04);
    v0c = FIELD(int32_t, setup, 0x0c);
    v14 = FIELD(int32_t, setup, 0x14);
    v1c = FIELD(int32_t, setup, 0x1c);
    v20 = FIELD(int32_t, setup, 0x20);
    v18 = FIELD(int32_t, setup, 0x18);
    v08 = FIELD(int32_t, setup, 0x08);

    diff = (int32_t)((uint32_t)v1c - (uint32_t)v14);
    v04_minus_v0c = (int32_t)((uint32_t)v04 - (uint32_t)v0c);
    src_row_adj = (int32_t)((uint32_t)src_stride + 2u * (uint32_t)v04_minus_v0c);
    dst_row_adj = (int32_t)((uint32_t)dst_stride - 2u * (uint32_t)diff);
    outer_count = (int32_t)((uint32_t)v20 - (uint32_t)v18);

    src_addr = src->data;
    src_addr = (uint32_t)(src_addr + (uint32_t)v08 * (uint32_t)src_stride + 2u * (uint32_t)v04);

    dst_addr = dst->data;
    dst_addr = (uint32_t)(dst_addr + (uint32_t)v18 * (uint32_t)dst_stride + 2u * (uint32_t)v14);

    if (setup[0] == 0) {
        int32_t v34 = FIELD(int32_t, setup, 0x34);
        int32_t v38 = FIELD(int32_t, setup, 0x38);
        int32_t v3c = FIELD(int32_t, setup, 0x3c);
        int32_t v40 = FIELD(int32_t, setup, 0x40);
        int32_t v44 = FIELD(int32_t, setup, 0x44);
        int32_t v48 = FIELD(int32_t, setup, 0x48);
        int32_t v4c = FIELD(int32_t, setup, 0x4c);
        int32_t v50 = FIELD(int32_t, setup, 0x50);
        uint32_t step_x = (uint32_t)v40 + (uint32_t)v40;
        int32_t stride_v50 = (int32_t)((uint32_t)src_stride * (uint32_t)v50);
        int32_t rows;
        int32_t y_acc;

        if (outer_count <= 0) {
            return 0;
        }

        rows = outer_count;
        y_acc = v44;

        for (;;) {
            y_acc = (int32_t)((uint32_t)y_acc + (uint32_t)v48);
            if (y_acc >= 0) {
                src_addr = (uint32_t)(src_addr + (uint32_t)src_stride);
                y_acc = (int32_t)((uint32_t)y_acc - (uint32_t)v4c);
            }

            {
                uint32_t saved_src = src_addr;
                int32_t x_acc = v34;

                if (diff > 0) {
                    uint32_t dst_row = dst_addr;
                    int32_t cnt = diff;

                    do {
                        x_acc = (int32_t)((uint32_t)x_acc + (uint32_t)v38);
                        if (x_acc >= 0) {
                            src_addr += 2;
                            x_acc = (int32_t)((uint32_t)x_acc - (uint32_t)v3c);
                        }

                        {
                            uint16_t a = LoadU16(src_addr);
                            uint16_t b = LoadU16(dst_row);
                            StoreU16(dst_row, Blend16(a, b));
                        }

                        dst_row += 2;
                        src_addr = (uint32_t)(src_addr + step_x);
                    } while (--cnt != 0);
                }

                src_addr = (uint32_t)(saved_src + (uint32_t)stride_v50);
                dst_addr = (uint32_t)(dst_addr + (uint32_t)dst_stride);
            }

            if (--rows == 0) {
                break;
            }
        }

        return 0;
    }

    {
        uint8_t odd = (uint8_t)((uint32_t)v14 & 1u);
        int32_t aligned = odd ? (int32_t)((uint32_t)diff - 1u) : diff;
        uint32_t rem7 = (uint32_t)aligned & 7u;
        int32_t chunks = Sar32(aligned, 3);
        int32_t tail = (int32_t)(rem7 >> 1);
        uint8_t rem_odd = (uint8_t)(rem7 & 1u);
        int32_t rows;

        if (outer_count <= 0) {
            return 0;
        }

        rows = outer_count;

        do {
            if (odd) {
                uint16_t a = LoadU16(src_addr);
                uint16_t b = LoadU16(dst_addr);
                StoreU16(dst_addr, Blend16(a, b));
                src_addr += 2;
                dst_addr += 2;
            }

            if (chunks > 0) {
                int32_t cnt = chunks;
                do {
                    int32_t i;
                    for (i = 0; i < 4; ++i) {
                        uint32_t si = LoadU32(src_addr);
                        uint32_t di = LoadU32(dst_addr);
                        StoreU32(dst_addr, Blend32(si, di));
                        src_addr += 4;
                        dst_addr += 4;
                    }
                } while (--cnt != 0);
            }

            if (tail > 0) {
                int32_t cnt = tail;
                do {
                    uint32_t si = LoadU32(src_addr);
                    uint32_t di = LoadU32(dst_addr);
                    StoreU32(dst_addr, Blend32(si, di));
                    src_addr += 4;
                    dst_addr += 4;
                } while (--cnt != 0);
            }

            if (rem_odd) {
                uint16_t a = LoadU16(src_addr);
                uint16_t b = LoadU16(dst_addr);
                StoreU16(dst_addr, Blend16(a, b));
                src_addr += 2;
                dst_addr += 2;
            }

            src_addr = (uint32_t)(src_addr + (uint32_t)src_row_adj);
            dst_addr = (uint32_t)(dst_addr + (uint32_t)dst_row_adj);
        } while (--rows != 0);

        return 0;
    }
}
