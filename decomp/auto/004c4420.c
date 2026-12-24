#include "../decomp.h"

/* clip and keyed-blit an RGB24 source surface onto a 32-bit destination surface */
typedef struct SurfaceL {
    uint32_t f00;   /* 0x00 */
    uint32_t data;  /* 0x04 */
    int32_t pitch;  /* 0x08 */
} SurfaceL;
_Static_assert(offsetof(SurfaceL, data) == 4 && offsetof(SurfaceL, pitch) == 8, "SurfaceL");

typedef struct BlitSetupL {
    uint8_t flag;       /* 0x00 */
    uint8_t pad01[3];   /* 0x01 */
    int32_t f04;        /* 0x04 */
    int32_t f08;        /* 0x08 */
    int32_t f0c;        /* 0x0c */
    int32_t pad10;      /* 0x10 */
    int32_t f14;        /* 0x14 */
    int32_t f18;        /* 0x18 */
    int32_t f1c;        /* 0x1c */
    int32_t f20;        /* 0x20 */
    int32_t pad24[4];   /* 0x24 */
    int32_t f34;        /* 0x34 */
    int32_t f38;        /* 0x38 */
    int32_t f3c;        /* 0x3c */
    int32_t f40;        /* 0x40 */
    int32_t f44;        /* 0x44 */
    int32_t f48;        /* 0x48 */
    int32_t f4c;        /* 0x4c */
    int32_t f50;        /* 0x50 */
} BlitSetupL;
_Static_assert(offsetof(BlitSetupL, flag) == 0 && offsetof(BlitSetupL, f04) == 0x04 &&
               offsetof(BlitSetupL, f08) == 0x08 && offsetof(BlitSetupL, f0c) == 0x0c &&
               offsetof(BlitSetupL, f14) == 0x14 && offsetof(BlitSetupL, f18) == 0x18 &&
               offsetof(BlitSetupL, f1c) == 0x1c && offsetof(BlitSetupL, f20) == 0x20 &&
               offsetof(BlitSetupL, f34) == 0x34 && offsetof(BlitSetupL, f38) == 0x38 &&
               offsetof(BlitSetupL, f3c) == 0x3c && offsetof(BlitSetupL, f40) == 0x40 &&
               offsetof(BlitSetupL, f44) == 0x44 && offsetof(BlitSetupL, f48) == 0x48 &&
               offsetof(BlitSetupL, f4c) == 0x4c && offsetof(BlitSetupL, f50) == 0x50 &&
               sizeof(BlitSetupL) == 0x54, "BlitSetupL");

static uint32_t Blit_Read32(uint32_t addr) {
    return *(volatile uint32_t *)(uintptr_t)addr;
}

static uint8_t Blit_Read8(uint32_t addr) {
    return *(volatile uint8_t *)(uintptr_t)addr;
}

static void Blit_Write8(uint32_t addr, uint8_t value) {
    *(volatile uint8_t *)(uintptr_t)addr = value;
}

static void Blit_WritePixelDirect(uint32_t dst, uint32_t src, uint32_t key) {
    uint32_t v = Blit_Read32(src);
    if (((v ^ key) & 0xffffffu) != 0) {
        uint8_t s0 = Blit_Read8(src);
        uint8_t s1 = Blit_Read8(src + 1u);
        uint8_t s2 = Blit_Read8(src + 2u);
        Blit_Write8(dst + 2u, s0);
        Blit_Write8(dst, s2);
        Blit_Write8(dst + 1u, s1);
        Blit_Write8(dst + 3u, 0xffu);
    }
}

GAME_FN(0x4c4420, CDECLCALL, uint32_t, Blit_Keyed_4c4420,
        (uint32_t param1, const SurfaceL *src, uint32_t param3, SurfaceL *dst,
         uint32_t key, int32_t x, int32_t y, const void *src_rect,
         const void *size, const void *clip_rect))
{
    BlitSetupL setup;

    if (CALL_CDECL(0x547180, dst, src, x, y, &setup, src_rect, size, clip_rect) != 0) {
        return 1;
    }

    int32_t src_pitch = src->pitch;
    int32_t dst_pitch = dst->pitch;
    uint8_t flag = setup.flag;

    int32_t width = (int32_t)((uint32_t)setup.f1c - (uint32_t)setup.f14);
    int32_t height = (int32_t)((uint32_t)setup.f20 - (uint32_t)setup.f18);

    uint32_t src_addr = src->data
                      + (uint32_t)setup.f08 * (uint32_t)src_pitch
                      + 3u * (uint32_t)setup.f04;
    uint32_t dst_addr = dst->data
                      + (uint32_t)setup.f18 * (uint32_t)dst_pitch
                      + 4u * (uint32_t)setup.f14;

    if (flag == 0) {
        if (height <= 0) {
            return 0;
        }

        uint32_t src_row_step = (uint32_t)src_pitch * (uint32_t)setup.f50;
        uint32_t src_pixel_step = 3u * (uint32_t)setup.f40;
        int32_t row_acc = setup.f44;
        uint32_t src_row = src_addr;
        uint32_t dst_row = dst_addr;

        for (int32_t row = 0; row < height; ++row) {
            row_acc = (int32_t)((uint32_t)row_acc + (uint32_t)setup.f48);
            if (row_acc >= 0) {
                src_row = src_row + (uint32_t)src_pitch;
                row_acc = (int32_t)((uint32_t)row_acc - (uint32_t)setup.f4c);
            }

            uint32_t current_row_src = src_row;

            if (width > 0) {
                int32_t pixel_acc = setup.f34;
                uint32_t s = current_row_src;
                uint32_t d = dst_row;

                for (int32_t i = 0; i < width; ++i) {
                    pixel_acc = (int32_t)((uint32_t)pixel_acc + (uint32_t)setup.f38);
                    if (pixel_acc >= 0) {
                        s = s + 3u;
                        pixel_acc = (int32_t)((uint32_t)pixel_acc - (uint32_t)setup.f3c);
                    }

                    Blit_WritePixelDirect(d, s, key);

                    s = s + src_pixel_step;
                    d = d + 4u;
                }
            }

            src_row = current_row_src + src_row_step;
            dst_row = dst_row + (uint32_t)dst_pitch;
        }

        return 0;
    }

    int32_t groups = width >> 3;
    int32_t remainder = width & 7;

    uint32_t t = (uint32_t)setup.f04 - (uint32_t)setup.f0c + (uint32_t)remainder;
    uint32_t src_row_delta = (uint32_t)src_pitch + 3u * t;
    uint32_t dst_row_delta = (uint32_t)dst_pitch
                           + 4u * ((uint32_t)remainder - (uint32_t)width);

    if (height <= 0) {
        return 0;
    }

    int32_t active_groups = (groups > 0) ? groups : 0;
    uint32_t group_pixels = (uint32_t)active_groups * 8u;
    uint32_t src_row = src_addr;
    uint32_t dst_row = dst_addr;

    for (int32_t row = 0; row < height; ++row) {
        for (uint32_t i = 0; i < group_pixels; ++i) {
            Blit_WritePixelDirect(dst_row + i * 4u, src_row + i * 3u, key);
        }

        if (remainder > 0) {
            uint32_t s = src_row + group_pixels * 3u;
            uint32_t d = dst_row + group_pixels * 4u;

            for (int32_t i = 0; i < remainder; ++i) {
                uint32_t v = Blit_Read32(s);
                if (((v ^ key) & 0xffffffu) != 0) {
                    uint8_t s0 = Blit_Read8(s);
                    uint8_t s1 = Blit_Read8(s + 1u);
                    uint8_t s2 = Blit_Read8(s + 2u);

                    uint32_t edx_value = (key & 0xffffff00u) | (uint32_t)s1;
                    uint32_t eax_value = (((v ^ key) & 0xffffff00u) | (uint32_t)s2);

                    CALL_FAST(0x4c4850, d, edx_value, eax_value, edx_value, (uint32_t)s0);
                }

                s = s + 3u;
                d = d + 4u;
            }
        }

        src_row = src_row + group_pixels * 3u + src_row_delta;
        dst_row = dst_row + group_pixels * 4u + dst_row_delta;
    }

    return 0;
}
