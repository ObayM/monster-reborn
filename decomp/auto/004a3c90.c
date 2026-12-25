#include "../decomp.h"

/* Copies a rectangular pixel region from a source surface into this surface, with
   color-key transparency, using either a simple stride or a fractional-stepped sampler. */
typedef union Obj_4a3c90 {
    uint32_t u[43];     /* u[i] is the dword at byte offset i*4 */
    uint8_t  b[0xac];
} Obj_4a3c90;

typedef struct Arg0_4a3c90 {
    uint32_t f0;        /* 0x00 */
    uint32_t f4;        /* 0x04 */
    Obj_4a3c90 *src;    /* 0x08 */
} Arg0_4a3c90;

_Static_assert(sizeof(Obj_4a3c90) == 0xac, "Obj_4a3c90 size");
_Static_assert(offsetof(Arg0_4a3c90, src) == 8, "Arg0_4a3c90 src");

GAME_FN(0x4a3c90, THISCALL, uint32_t, Canvas_FlipKeepAlphaKeyed, (Obj_4a3c90 *self, Arg0_4a3c90 *p0, uint32_t p1, uint32_t p2, uint32_t p3, uint32_t p4, uint32_t p5)) {
    Obj_4a3c90 *src = p0->src;

    if (CALL(Canvas_ClipFlipBlit, self, p0, p1, p2, p3, p4, p5) != 0)
        return 0;

    uint32_t W = self->u[0x80 / 4] - self->u[0x78 / 4];
    uint32_t H = self->u[0x84 / 4] - self->u[0x7c / 4];
    uint32_t dst_adj = self->u[0x28 / 4] - (W << 2);
    uint32_t src_stride = src->u[0x28 / 4];
    uint32_t src_base = self->u[0x6c / 4] * src_stride + self->u[0x70 / 4] * 4 + src->u[0x08 / 4];
    uint32_t dst_base = self->u[0x28 / 4] * self->u[0x7c / 4] + self->u[0x78 / 4] * 4 + self->u[0x08 / 4];

    if (self->b[0x89] == 1) {
        uint32_t key = src->u[0x50 / 4];
        uint32_t t68 = self->u[0x68 / 4];
        uint32_t t70 = self->u[0x70 / 4];
        uint32_t row_adv = src_stride + (((t68 << 30) - t68 + t70) << 2);
        uint32_t sp = src_base;
        uint32_t dp = dst_base;
        uint32_t keyreg = key;
        uint32_t rows = H;
        do {
            uint32_t cnt = W;
            do {
                uint32_t val = *(volatile uint32_t *)(sp - 4);
                sp -= 4;
                /* the key register is overwritten with the destination alpha byte, as in the original */
                if (val != keyreg) {
                    uint32_t old = *(volatile uint32_t *)dp;
                    keyreg = old & 0xff000000u;
                    *(volatile uint32_t *)dp = (val & 0x00ffffffu) | keyreg;
                }
                dp += 4;
            } while (--cnt != 0);
            dp += dst_adj;
            sp += row_adv;
        } while (--rows != 0);
    } else {
        uint32_t negstep = (uint32_t)(0u - self->u[0x98 / 4]) << 2;
        uint32_t row_src_step = self->u[0xa8 / 4] * src_stride;
        uint32_t col_init = self->u[0x8c / 4];
        uint32_t row_init = self->u[0x9c / 4];
        uint32_t col_step = self->u[0x90 / 4];
        uint32_t row_step = self->u[0xa0 / 4];
        uint32_t col_sub = self->u[0x94 / 4];
        uint32_t row_sub = self->u[0xa4 / 4];
        uint32_t key = src->u[0x50 / 4];
        uint32_t sp = src_base;
        uint32_t dp = dst_base;
        uint32_t acc_row = row_init;
        uint32_t rows = H;
        do {
            uint32_t row_saved = sp;
            uint32_t acc = col_init;
            uint32_t cnt = W;
            do {
                uint32_t val = *(volatile uint32_t *)(sp - 4);
                sp += negstep;
                if (val != key) {
                    uint32_t old = *(volatile uint32_t *)dp;
                    *(volatile uint32_t *)dp = (val & 0x00ffffffu) | (old & 0xff000000u);
                }
                dp += 4;
                uint32_t sum = acc + col_step;
                if (sum < acc) {
                    sp -= 4;
                    acc = sum - col_sub;
                } else {
                    acc = sum;
                }
            } while (--cnt != 0);
            sp = row_saved;
            dp += dst_adj;
            sp += row_src_step;
            uint32_t sum2 = acc_row + row_step;
            if (sum2 < acc_row) {
                sp += src_stride;
                acc_row = sum2 - row_sub;
            } else {
                acc_row = sum2;
            }
        } while (--rows != 0);
    }
    return 0;
}
