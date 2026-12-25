#include "../decomp.h"

/* Makes the style reached while laying out the starting style. */
GAME_FN(0x4595c0, THISCALL, uint32_t, TextLayout_KeepCurrentStyle, (uint8_t *self)) {
    FIELD(uint32_t, self, 0x10) = FIELD(uint32_t, self, 0x80);
    FIELD(uint32_t, self, 0x14) = FIELD(uint32_t, self, 0x84);
    FIELD(uint32_t, self, 0x18) = FIELD(uint32_t, self, 0x88);
    FIELD(uint32_t, self, 0x1c) = FIELD(uint32_t, self, 0x8c);
    FIELD(uint32_t, self, 0x20) = FIELD(uint32_t, self, 0x90);
    FIELD(uint32_t, self, 0x24) = FIELD(uint32_t, self, 0x94);
    FIELD(uint32_t, self, 0x28) = FIELD(uint32_t, self, 0x98);
    FIELD(uint32_t, self, 0x2c) = FIELD(uint32_t, self, 0x9c);
    FIELD(uint32_t, self, 0x30) = FIELD(uint32_t, self, 0xa0);

    uint8_t *dst = self + 0x34;
    uint8_t *src = self + 0xa4;

    if (dst != src) {
        uint32_t src_begin = FIELD(uint32_t, src, 0x04);
        uint32_t src_count;
        if (src_begin == 0) {
            src_count = 0;
        } else {
            src_count = (uint32_t)((int32_t)(FIELD(uint32_t, src, 0x08) - src_begin) >> 2);
        }

        uint32_t dst_begin = FIELD(uint32_t, dst, 0x04);
        uint32_t dst_count;
        if (dst_begin == 0) {
            dst_count = 0;
        } else {
            dst_count = (uint32_t)((int32_t)(FIELD(uint32_t, dst, 0x08) - dst_begin) >> 2);
        }

        if (src_count <= dst_count) {
            uint32_t src_end = FIELD(uint32_t, src, 0x08);
            uint32_t new_end = CALL(Vector_CopyDwords, src_begin, src_end, dst_begin);
            uint32_t old_end = FIELD(uint32_t, dst, 0x08);
            CALL(Vector8_DestroyNothing, new_end, old_end);

            uint32_t src_size2 = CALL(Vector_Size, src);
            uint32_t begin2 = FIELD(uint32_t, dst, 0x04);
            FIELD(uint32_t, dst, 0x08) = begin2 + src_size2 * 4;
        } else {
            uint32_t needed = CALL(Vector_Size, src);
            uint32_t capacity = CALL(Vector_Capacity, dst);

            if (needed <= capacity) {
                uint32_t first_begin = FIELD(uint32_t, src, 0x04);
                uint32_t dst_size = CALL(Vector_Size, dst);
                uint32_t copy_dst = FIELD(uint32_t, dst, 0x04);
                uint32_t copy_src = FIELD(uint32_t, src, 0x04);
                uint32_t midpoint = first_begin + dst_size * 4;

                CALL(Vector_CopyDwords, copy_src, midpoint, copy_dst);

                uint32_t old_dst_end = FIELD(uint32_t, dst, 0x08);
                uint32_t src_end = FIELD(uint32_t, src, 0x08);
                CALL(Vector_CopyDwordsTo, midpoint, src_end, old_dst_end);

                uint32_t src_size2 = CALL(Vector_Size, src);
                uint32_t begin2 = FIELD(uint32_t, dst, 0x04);
                FIELD(uint32_t, dst, 0x08) = begin2 + src_size2 * 4;
            } else {
                uint32_t old_end = FIELD(uint32_t, dst, 0x08);
                uint32_t old_begin = FIELD(uint32_t, dst, 0x04);
                CALL(Vector8_DestroyNothing, old_begin, old_end);

                uint32_t old_begin2 = FIELD(uint32_t, dst, 0x04);
                CALL(Mem_Free, old_begin2);

                int32_t count = (int32_t)CALL(Vector_Size, src);
                if (count < 0) {
                    count = 0;
                }
                uint32_t alloc_size = (uint32_t)count * 4;
                uint32_t alloc = CALL(Mem_Alloc, alloc_size);
                FIELD(uint32_t, dst, 0x04) = alloc;

                uint32_t src_end = FIELD(uint32_t, src, 0x08);
                uint32_t src_begin2 = FIELD(uint32_t, src, 0x04);
                uint32_t new_end = CALL(Vector_CopyDwordsTo, src_begin2, src_end, alloc);
                FIELD(uint32_t, dst, 0x08) = new_end;
                FIELD(uint32_t, dst, 0x0c) = new_end;
            }
        }
    }

    CALL(Vector_AssignDwords, self + 0x44, self + 0xb4);
    CALL(Vector_AssignDwords, self + 0x54, self + 0xc4);

    FIELD(uint8_t, self, 0x64) = FIELD(uint8_t, self, 0xd4);
    FIELD(uint8_t, self, 0x65) = FIELD(uint8_t, self, 0xd5);
    FIELD(uint8_t, self, 0x66) = FIELD(uint8_t, self, 0xd6);
    FIELD(uint8_t, self, 0x67) = FIELD(uint8_t, self, 0xd7);
    FIELD(uint32_t, self, 0x68) = FIELD(uint32_t, self, 0xd8);
    FIELD(uint32_t, self, 0x6c) = FIELD(uint32_t, self, 0xdc);
    FIELD(uint32_t, self, 0x70) = FIELD(uint32_t, self, 0xe0);
    FIELD(uint32_t, self, 0x74) = FIELD(uint32_t, self, 0xe4);

    uint32_t retval = FIELD(uint32_t, self, 0xe8);
    FIELD(uint32_t, self, 0x78) = retval;
    return retval;
}
