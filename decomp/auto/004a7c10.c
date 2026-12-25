#include "../decomp.h"

typedef struct Vec16Vec {
    uint32_t field0; /* 0x00 */
    uint32_t first;  /* 0x04 */
    uint32_t last;   /* 0x08 */
    uint32_t end;    /* 0x0c */
} Vec16Vec;
_Static_assert(offsetof(Vec16Vec, first) == 4 &&
               offsetof(Vec16Vec, last) == 8 &&
               offsetof(Vec16Vec, end) == 0xc, "Vec16Vec");

/* std::vector<16-byte element>::insert(pos, count, value) */
GAME_FN(0x4a7c10, THISCALL, void, Vector_InsertRectRefs,
        (Vec16Vec *self, uint32_t pos, uint32_t count, uint32_t value))
{
    uint32_t last = self->last;
    int32_t spare = ((int32_t)(self->end - last)) >> 4;

    if ((uint32_t)spare >= count) {
        int32_t tail_count = ((int32_t)(last - pos)) >> 4;

        if ((uint32_t)tail_count >= count) {
            /* enough elements after pos: shift the tail right, then fill the gap at pos */
            if (count == 0)
                return;

            uint32_t bytes = count << 4;
            uint32_t src = last - bytes;
            uint32_t dst = last;

            while (src != last) {
                if (dst != 0) {
                    *(uint32_t *)(dst + 0)  = *(uint32_t *)(src + 0);
                    *(uint32_t *)(dst + 4)  = *(uint32_t *)(src + 4);
                    *(uint32_t *)(dst + 8)  = *(uint32_t *)(src + 8);
                    *(uint32_t *)(dst + 12) = *(uint32_t *)(src + 12);
                }
                src += 16;
                dst += 16;
            }

            uint32_t tail_src = self->last - bytes;
            uint32_t tail_dst = self->last;
            if (tail_src != pos) {
                do {
                    tail_src -= 16;
                    tail_dst -= 16;
                    *(uint32_t *)(tail_dst + 0)  = *(uint32_t *)(tail_src + 0);
                    *(uint32_t *)(tail_dst + 4)  = *(uint32_t *)(tail_src + 4);
                    *(uint32_t *)(tail_dst + 8)  = *(uint32_t *)(tail_src + 8);
                    *(uint32_t *)(tail_dst + 12) = *(uint32_t *)(tail_src + 12);
                } while (tail_src != pos);
            }

            uint32_t fill_end = bytes + pos;
            uint32_t fill = pos;
            if (fill != fill_end) {
                do {
                    *(uint32_t *)(fill + 0)  = *(uint32_t *)(value + 0);
                    *(uint32_t *)(fill + 4)  = *(uint32_t *)(value + 4);
                    *(uint32_t *)(fill + 8)  = *(uint32_t *)(value + 8);
                    *(uint32_t *)(fill + 12) = *(uint32_t *)(value + 12);
                    fill += 16;
                } while (fill != fill_end);
            }

            self->last = self->last + bytes;
            return;
        } else {
            /* the shifted tail runs past the end, part of count fills the space there */
            uint32_t bytes = count << 4;
            uint32_t after = pos + bytes;

            if (pos != last) {
                uint32_t src = pos;
                uint32_t dst = after;
                while (src != last) {
                    if (dst != 0) {
                        *(uint32_t *)(dst + 0)  = *(uint32_t *)(src + 0);
                        *(uint32_t *)(dst + 4)  = *(uint32_t *)(src + 4);
                        *(uint32_t *)(dst + 8)  = *(uint32_t *)(src + 8);
                        *(uint32_t *)(dst + 12) = *(uint32_t *)(src + 12);
                    }
                    src += 16;
                    dst += 16;
                }
            }

            uint32_t old_last = self->last;
            uint32_t moved = ((int32_t)(old_last - pos)) >> 4;
            uint32_t extra = count - moved;
            uint32_t dst = old_last;

            if (extra != 0) {
                do {
                    if (dst != 0) {
                        *(uint32_t *)(dst + 0)  = *(uint32_t *)(value + 0);
                        *(uint32_t *)(dst + 4)  = *(uint32_t *)(value + 4);
                        *(uint32_t *)(dst + 8)  = *(uint32_t *)(value + 8);
                        *(uint32_t *)(dst + 12) = *(uint32_t *)(value + 12);
                    }
                    dst += 16;
                    extra--;
                } while (extra != 0);
            }

            uint32_t fill_end = self->last;
            uint32_t fill = pos;
            if (fill != fill_end) {
                do {
                    *(uint32_t *)(fill + 0)  = *(uint32_t *)(value + 0);
                    *(uint32_t *)(fill + 4)  = *(uint32_t *)(value + 4);
                    *(uint32_t *)(fill + 8)  = *(uint32_t *)(value + 8);
                    *(uint32_t *)(fill + 12) = *(uint32_t *)(value + 12);
                    fill += 16;
                } while (fill != fill_end);
            }

            self->last = self->last + bytes;
            return;
        }
    } else {
        /* not enough room: allocate a bigger buffer and move everything over */
        uint32_t old_first = self->first;
        uint32_t size;
        uint32_t max_count;

        if (old_first == 0) {
            size = 0;
            max_count = count;
        } else {
            size = ((int32_t)(last - old_first)) >> 4;
            max_count = (count < size) ? size : count;
        }

        uint32_t newcap = size + max_count;
        uint32_t alloc_count = ((int32_t)newcap >= 0) ? newcap : 0;
        uint32_t alloc_bytes = alloc_count << 4;
        uint32_t newbuf = CALL(Mem_Alloc, alloc_bytes);

        uint32_t dst = newbuf;
        uint32_t src = self->first;
        while (src != pos) {
            if (dst != 0) {
                *(uint32_t *)(dst + 0)  = *(uint32_t *)(src + 0);
                *(uint32_t *)(dst + 4)  = *(uint32_t *)(src + 4);
                *(uint32_t *)(dst + 8)  = *(uint32_t *)(src + 8);
                *(uint32_t *)(dst + 12) = *(uint32_t *)(src + 12);
            }
            src += 16;
            dst += 16;
        }

        uint32_t fill = dst;
        uint32_t left = count;
        if (count != 0) {
            do {
                if (fill != 0) {
                    *(uint32_t *)(fill + 0)  = *(uint32_t *)(value + 0);
                    *(uint32_t *)(fill + 4)  = *(uint32_t *)(value + 4);
                    *(uint32_t *)(fill + 8)  = *(uint32_t *)(value + 8);
                    *(uint32_t *)(fill + 12) = *(uint32_t *)(value + 12);
                }
                fill += 16;
                left--;
            } while (left != 0);
        }

        uint32_t old_last = self->last;
        uint32_t bytes = count << 4;
        uint32_t suffix_dst = dst + bytes;

        if (pos != old_last) {
            uint32_t tail_src = pos;
            uint32_t tail_dst = suffix_dst;
            while (tail_src != old_last) {
                if (tail_dst != 0) {
                    *(uint32_t *)(tail_dst + 0)  = *(uint32_t *)(tail_src + 0);
                    *(uint32_t *)(tail_dst + 4)  = *(uint32_t *)(tail_src + 4);
                    *(uint32_t *)(tail_dst + 8)  = *(uint32_t *)(tail_src + 8);
                    *(uint32_t *)(tail_dst + 12) = *(uint32_t *)(tail_src + 12);
                }
                tail_src += 16;
                tail_dst += 16;
            }
        }

        CALL(Mem_Free, self->first);

        uint32_t first_after = self->first;
        self->end = newbuf + (newcap << 4);

        if (first_after == 0) {
            self->first = newbuf;
            self->last = newbuf + (count << 4);
        } else {
            uint32_t old_last_after = self->last;
            self->first = newbuf;
            uint32_t newsize = (((int32_t)(old_last_after - first_after)) >> 4) + count;
            self->last = newbuf + (newsize << 4);
        }
    }
}
