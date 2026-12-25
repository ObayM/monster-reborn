#include "../decomp.h"

static uint32_t BlendPixel_49b300(uint32_t src, uint32_t dst)
{
    uint32_t inv = ~dst;
    uint32_t a = src & inv;
    uint32_t b = src ^ inv;

    a <<= 1;
    b &= 0x00fefefeu;
    a += b;
    a &= 0x01010100u;
    a >>= 8;
    a += 0x007f7f7fu;
    a ^= 0x007f7f7fu;

    return (dst | a) - (src | a);
}

/* blends a clipped source surface into the destination with stepped sampling */
GAME_FN(0x49b300, THISCALL, uint32_t, BlitBlend_49b300,
        (uint8_t *self, uint8_t *arg1, uint32_t arg2, uint32_t arg3,
         uint32_t arg4, uint32_t arg5, uint32_t arg6))
{
    uint32_t src_desc_bits = FIELD(uint32_t, arg1, 8);
    uint8_t *src_desc = (uint8_t *)(uintptr_t)src_desc_bits;

    if (CALL(Rect_UpdateClipped, self, arg1, arg2, arg3, arg4, arg5, arg6) != 0) {
        return 0;
    }

    uint32_t right = FIELD(uint32_t, self, 0x84);
    uint32_t left = FIELD(uint32_t, self, 0x78);
    uint32_t bottom = FIELD(uint32_t, self, 0x80);
    uint32_t top = FIELD(uint32_t, self, 0x7c);
    uint32_t dest_pitch = FIELD(uint32_t, self, 0x28);

    uint32_t outer_count = right - top;
    uint32_t inner_count = bottom - left;
    uint32_t dest_row_adjust = dest_pitch - (inner_count << 2);

    uint32_t src_pitch = FIELD(uint32_t, src_desc, 0x28);
    uint32_t b = FIELD(uint32_t, self, 0x70);

    uint32_t src_addr = FIELD(uint32_t, src_desc, 8)
                      + FIELD(uint32_t, self, 0x6c) * src_pitch
                      + (b << 2);
    uint32_t dst_addr = FIELD(uint32_t, self, 8)
                      + dest_pitch * top
                      + (left << 2);

    uint8_t mode = FIELD(uint8_t, self, 0x89);

    if (mode == 1) {
        uint32_t a = FIELD(uint32_t, self, 0x68);
        uint32_t src_row_step = src_pitch + (((a << 30) - a + b) << 2);
        uint32_t rows = outer_count;

        do {
            uint32_t cols = inner_count;
            do {
                uint32_t src_word = *(uint32_t *)(uintptr_t)(src_addr - 4);
                src_addr -= 4;

                uint32_t dst_word = *(uint32_t *)(uintptr_t)dst_addr;
                *(uint32_t *)(uintptr_t)dst_addr = BlendPixel_49b300(src_word, dst_word);
                dst_addr += 4;
            } while (--cols != 0);

            dst_addr += dest_row_adjust;
            src_addr += src_row_step;
        } while (--rows != 0);

        return 0;
    }

    uint32_t neg_step = (0u - FIELD(uint32_t, self, 0x98)) << 2;
    uint32_t row_src_step = FIELD(uint32_t, self, 0xa8) * src_pitch;

    uint32_t acc_x_reset = FIELD(uint32_t, self, 0x8c);
    uint32_t acc_y = FIELD(uint32_t, self, 0x9c);
    uint32_t add_x = FIELD(uint32_t, self, 0x90);
    uint32_t sub_x = FIELD(uint32_t, self, 0x94);
    uint32_t add_y = FIELD(uint32_t, self, 0xa0);
    uint32_t sub_y = FIELD(uint32_t, self, 0xa4);

    uint32_t rows = outer_count;

    do {
        uint32_t acc_x = acc_x_reset;
        uint32_t row_src_addr = src_addr;
        uint32_t cols = inner_count;

        do {
            uint32_t src_word = *(uint32_t *)(uintptr_t)(src_addr - 4);
            uint32_t dst_word = *(uint32_t *)(uintptr_t)dst_addr;
            *(uint32_t *)(uintptr_t)dst_addr = BlendPixel_49b300(src_word, dst_word);

            src_addr += neg_step;
            dst_addr += 4;

            uint32_t old_acc_x = acc_x;
            acc_x += add_x;
            if (acc_x < old_acc_x) {
                src_addr -= 4;
                acc_x -= sub_x;
            }
        } while (--cols != 0);

        src_addr = row_src_addr + row_src_step;
        dst_addr += dest_row_adjust;

        uint32_t old_acc_y = acc_y;
        acc_y += add_y;
        if (acc_y < old_acc_y) {
            src_addr += src_pitch;
            acc_y -= sub_y;
        }
    } while (--rows != 0);

    return 0;
}
