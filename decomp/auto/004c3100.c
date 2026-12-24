#include "../decomp.h"

typedef struct Surface Surface;
struct Surface {
    uint32_t unknown0; /* 0x00 */
    uint8_t *pixels;   /* 0x04 */
    int32_t pitch;     /* 0x08 */
};
_Static_assert(offsetof(Surface, unknown0) == 0 && offsetof(Surface, pixels) == 4 &&
               offsetof(Surface, pitch) == 8, "Surface");

typedef struct BlitSetup BlitSetup;
struct BlitSetup {
    uint8_t flag;          /* 0x00 */
    uint8_t pad01[3];      /* 0x01 */
    int32_t local_50;      /* 0x04 */
    int32_t local_4c;      /* 0x08 */
    int32_t local_48;      /* 0x0c */
    uint8_t pad10[4];      /* 0x10 */
    int32_t local_40;      /* 0x14 */
    int32_t local_3c;      /* 0x18 */
    int32_t local_38;      /* 0x1c */
    int32_t local_34;      /* 0x20 */
    uint8_t pad24[0x10];   /* 0x24 */
    int32_t local_20;      /* 0x34 */
    int32_t local_1c;      /* 0x38 */
    int32_t local_18;      /* 0x3c */
    int32_t local_14;      /* 0x40 */
    int32_t local_10;      /* 0x44 */
    int32_t local_c;       /* 0x48 */
    int32_t local_8;       /* 0x4c */
    int32_t local_4;       /* 0x50 */
};
_Static_assert(offsetof(BlitSetup, flag) == 0 &&
               offsetof(BlitSetup, local_50) == 0x04 &&
               offsetof(BlitSetup, local_4c) == 0x08 &&
               offsetof(BlitSetup, local_48) == 0x0c &&
               offsetof(BlitSetup, local_40) == 0x14 &&
               offsetof(BlitSetup, local_3c) == 0x18 &&
               offsetof(BlitSetup, local_38) == 0x1c &&
               offsetof(BlitSetup, local_34) == 0x20 &&
               offsetof(BlitSetup, local_20) == 0x34 &&
               offsetof(BlitSetup, local_1c) == 0x38 &&
               offsetof(BlitSetup, local_18) == 0x3c &&
               offsetof(BlitSetup, local_14) == 0x40 &&
               offsetof(BlitSetup, local_10) == 0x44 &&
               offsetof(BlitSetup, local_c) == 0x48 &&
               offsetof(BlitSetup, local_8) == 0x4c &&
               offsetof(BlitSetup, local_4) == 0x50 &&
               sizeof(BlitSetup) == 0x54, "BlitSetup");

static uint8_t *Blit_PtrFrom32(uint32_t addr) {
    return (uint8_t *)(uintptr_t)addr;
}

static uint8_t *Blit_PtrAdd(uint8_t *p, uint32_t off) {
    return (uint8_t *)(uintptr_t)((uint32_t)(uintptr_t)p + off);
}

static uint16_t Blit_Read16(const uint8_t *p) {
    return (uint16_t)((uint16_t)p[0] | ((uint16_t)p[1] << 8));
}

static void Blit_Write16(uint8_t *p, uint16_t v) {
    p[0] = (uint8_t)v;
    p[1] = (uint8_t)(v >> 8);
}

static void Blit_StoreGuest32(uint32_t off, uint32_t v) {
    *(volatile uint32_t *)((uint8_t *)guest_frame() + off) = v;
}

/* Clipped, optionally scaled 16-bit source-to-32-bit-cell blit with transparent threshold. */
GAME_FN(0x4c3100, CDECLCALL, uint32_t, Blit_Convert_4c3100,
        (uint32_t unused0, Surface *src, uint32_t unused2, Surface *dst,
         uint32_t threshold_arg, int32_t x, int32_t y,
         uint32_t src_rect, uint32_t size_arg, uint32_t clip_rect))
{
    BlitSetup *setup;
    uint32_t r;
    uint32_t src_pitch;
    uint32_t dst_pitch;
    uint32_t src_row_off;
    uint32_t dst_row_off;
    uint32_t src_addr;
    uint32_t dst_addr;
    uint8_t *src_ptr;
    uint8_t *dst_ptr;
    int32_t width;
    int32_t height;
    uint16_t threshold;
    uint8_t flag;

    setup = (BlitSetup *)((uint8_t *)guest_frame() + 0x1c);

    r = CALL_CDECL(0x547180, dst, src, x, y, setup, src_rect, size_arg, clip_rect);
    if (r != 0) {
        return 1;
    }

    threshold = (uint16_t)threshold_arg;

    src_pitch = (uint32_t)src->pitch;
    width = (int32_t)((uint32_t)setup->local_38 - (uint32_t)setup->local_40);
    dst_pitch = (uint32_t)dst->pitch;

    Blit_StoreGuest32(0x8c, dst_pitch);

    src_row_off = (uint32_t)setup->local_4c * src_pitch;
    dst_row_off = (uint32_t)setup->local_3c * dst_pitch;
    height = (int32_t)((uint32_t)setup->local_34 - (uint32_t)setup->local_3c);

    Blit_StoreGuest32(0x98, src_row_off);
    Blit_StoreGuest32(0x94, src_pitch);

    src_addr = (uint32_t)(uintptr_t)src->pixels
             + src_row_off
             + (uint32_t)setup->local_50 * 2u;

    dst_addr = (uint32_t)(uintptr_t)dst->pixels
             + dst_row_off
             + (uint32_t)setup->local_40 * 4u;

    flag = setup->flag;
    Blit_StoreGuest32(0x98, dst_addr);

    src_ptr = Blit_PtrFrom32(src_addr);
    dst_ptr = Blit_PtrFrom32(dst_addr);

    if (flag == 0) {
        uint32_t base_step_x;
        uint32_t base_step_y;
        uint32_t acc_y;
        uint32_t step_y;
        uint32_t wrap_y;
        uint32_t acc_x_init;
        uint32_t step_x;
        uint32_t wrap_x;
        int32_t rows;
        uint8_t *row_src;
        uint8_t *row_dst;

        base_step_x = (uint32_t)setup->local_14 * 2u;
        base_step_y = src_pitch * (uint32_t)setup->local_4;
        acc_x_init = (uint32_t)setup->local_20;
        step_x = (uint32_t)setup->local_1c;
        step_y = (uint32_t)setup->local_c;
        wrap_x = (uint32_t)setup->local_18;
        wrap_y = (uint32_t)setup->local_8;
        acc_y = (uint32_t)setup->local_10;

        Blit_StoreGuest32(0x78, step_y);
        Blit_StoreGuest32(0x80, wrap_y);
        Blit_StoreGuest32(0x90, acc_y);

        if (height <= 0) {
            return 0;
        }

        Blit_StoreGuest32(0x88, (uint32_t)height);
        rows = height;

        do {
            acc_y += step_y;
            Blit_StoreGuest32(0x90, acc_y);

            if ((acc_y & 0x80000000u) == 0u) {
                src_ptr = Blit_PtrAdd(src_ptr, src_pitch);
                acc_y -= wrap_y;
                Blit_StoreGuest32(0x90, acc_y);
            }

            row_src = src_ptr;
            row_dst = dst_ptr;

            if (width > 0) {
                int32_t cols;
                uint32_t acc_x;
                uint8_t *sp;
                uint8_t *dp;

                cols = width;
                acc_x = acc_x_init;
                sp = row_src;
                dp = row_dst;

                do {
                    uint16_t v;

                    acc_x += step_x;
                    if ((acc_x & 0x80000000u) == 0u) {
                        sp = Blit_PtrAdd(sp, 2u);
                        acc_x -= wrap_x;
                    }

                    v = Blit_Read16(sp);
                    if (v != threshold) {
                        Blit_Write16(dp, v);
                        dp[2] = 0x0f;
                    }

                    dp = Blit_PtrAdd(dp, 4u);
                    sp = Blit_PtrAdd(sp, base_step_x);
                    --cols;
                } while (cols != 0);
            }

            dst_ptr = Blit_PtrAdd(row_dst, dst_pitch);
            src_ptr = Blit_PtrAdd(row_src, base_step_y);
            --rows;

            Blit_StoreGuest32(0x98, (uint32_t)(uintptr_t)dst_ptr);
            Blit_StoreGuest32(0x88, (uint32_t)rows);
        } while (rows != 0);

        return 0;
    } else {
        int32_t chunk_count;
        uint32_t rem;
        uint32_t src_adj;
        uint32_t dst_adj;
        int32_t rows;
        int32_t chunks;
        uint32_t n;
        uint8_t *sp;
        uint8_t *dp;
        int i;

        if (width < 0) {
            chunk_count = (int32_t)(((uint32_t)width >> 3) | 0xE0000000u);
        } else {
            chunk_count = (int32_t)((uint32_t)width >> 3);
        }
        rem = (uint32_t)width & 7u;

        Blit_StoreGuest32(0x90, (uint32_t)chunk_count);

        {
            uint32_t t = (uint32_t)setup->local_50 - (uint32_t)setup->local_48 + rem;
            Blit_StoreGuest32(0x88, rem);
            src_adj = src_pitch + t * 2u;
        }

        Blit_StoreGuest32(0x78, src_adj);

        dst_adj = dst_pitch + (rem - (uint32_t)width) * 4u;
        Blit_StoreGuest32(0x8c, dst_adj);

        if (height <= 0) {
            return 0;
        }

        Blit_StoreGuest32(0x94, (uint32_t)height);
        rows = height;

        do {
            if (chunk_count > 0) {
                chunks = chunk_count;
                sp = src_ptr;
                dp = dst_ptr;

                do {
                    for (i = 0; i < 8; ++i) {
                        uint16_t v;

                        v = Blit_Read16(sp);
                        if (v != threshold) {
                            Blit_Write16(dp, v);
                            dp[2] = 0x0f;
                        }
                        sp = Blit_PtrAdd(sp, 2u);
                        dp = Blit_PtrAdd(dp, 4u);
                    }
                    --chunks;
                } while (chunks != 0);

                src_ptr = sp;
                dst_ptr = dp;
                Blit_StoreGuest32(0x98, (uint32_t)(uintptr_t)dst_ptr);
            }

            if (rem != 0u) {
                n = rem;
                sp = src_ptr;
                dp = dst_ptr;

                do {
                    uint16_t v;

                    v = Blit_Read16(sp);
                    if (v != threshold) {
                        Blit_Write16(dp, v);
                        dp[2] = 0x0f;
                    }
                    sp = Blit_PtrAdd(sp, 2u);
                    dp = Blit_PtrAdd(dp, 4u);
                    --n;
                } while (n != 0);
            }

            dst_ptr = Blit_PtrAdd(dst_ptr, dst_adj);
            src_ptr = Blit_PtrAdd(src_ptr, src_adj);
            --rows;

            Blit_StoreGuest32(0x98, (uint32_t)(uintptr_t)dst_ptr);
            Blit_StoreGuest32(0x94, (uint32_t)rows);
        } while (rows != 0);

        return 0;
    }
}
