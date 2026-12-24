#include "../decomp.h"

typedef struct Vec20 {
    uint32_t reserved; /* 0x00 */
    uint32_t begin;    /* 0x04 */
    uint32_t end;      /* 0x08 */
    uint32_t cap;      /* 0x0c */
} Vec20;
_Static_assert(offsetof(Vec20, begin) == 0x04 && offsetof(Vec20, end) == 0x08 &&
               offsetof(Vec20, cap) == 0x0c, "Vec20");

static void Copy5Dwords(uint32_t dst, uint32_t src) {
    volatile uint32_t *d = (volatile uint32_t *)(uintptr_t)dst;
    volatile uint32_t *s = (volatile uint32_t *)(uintptr_t)src;
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
    d[3] = s[3];
    d[4] = s[4];
}

/* Inserts count copies of a 20-byte value at pos in a vector, growing the buffer if needed. */
GAME_FN(0x548bd0, THISCALL, uint32_t, Vec20_InsertN_548bd0,
        (Vec20 *self, uint32_t pos, uint32_t count, uint32_t value)) {
    uint32_t end0 = self->end;
    uint32_t rem_cap = (uint32_t)((int32_t)(self->cap - end0) / 20);

    if (rem_cap < count) {
        uint32_t begin0 = self->begin;
        uint32_t size = 0;
        uint32_t maxcnt;

        if (begin0 != 0) {
            size = (uint32_t)((int32_t)(end0 - begin0) / 20);
            maxcnt = (count < size) ? size : count;
        } else {
            maxcnt = count;
        }

        uint32_t raw_cap = size + maxcnt;
        uint32_t alloc_cap = ((int32_t)raw_cap < 0) ? 0u : raw_cap;
        uint32_t newbuf = CALL_CDECL(0x54a1d0, alloc_cap * 20u);

        uint32_t src = begin0;
        uint32_t dst = newbuf;
        while (src != pos) {
            if (dst != 0) Copy5Dwords(dst, src);
            src += 20u;
            dst += 20u;
        }

        uint32_t dest_start = dst;
        if (count != 0) {
            uint32_t cur = dest_start;
            uint32_t k = count;
            do {
                if (cur != 0) Copy5Dwords(cur, value);
                cur += 20u;
                k -= 1u;
            } while (k != 0);
        }

        uint32_t nbytes = count * 20u;
        uint32_t suff_dst = dest_start + nbytes;
        if (pos != end0) {
            uint32_t s = pos;
            uint32_t d = suff_dst;
            while (s != end0) {
                if (d != 0) Copy5Dwords(d, s);
                s += 20u;
                d += 20u;
            }
        }

        CALL_CDECL(0x54a2d0, begin0);
        self->cap = newbuf + raw_cap * 20u;

        if (begin0 == 0) {
            self->begin = newbuf;
            uint32_t newend = newbuf + count * 20u;
            self->end = newend;
            return newend;
        } else {
            uint32_t end_before = self->end;
            self->begin = newbuf;
            uint32_t size2 = (uint32_t)((int32_t)(end_before - begin0) / 20);
            uint32_t total = count + size2;
            uint32_t newend = newbuf + total * 20u;
            self->end = newend;
            return newend;
        }
    } else {
        int32_t diff = (int32_t)(end0 - pos);
        uint32_t tail = (uint32_t)(diff / 20);
        uint32_t low_product = 0x66666667u * (end0 - pos);

        if (tail < count) {
            uint32_t nbytes = count * 20u;
            if (pos != end0) {
                uint32_t d = pos + nbytes;
                uint32_t s = d - nbytes;
                while (s != end0) {
                    if (d != 0) Copy5Dwords(d, s);
                    s += 20u;
                    d += 20u;
                }
            }

            uint32_t end2 = self->end;
            uint32_t tail2 = (uint32_t)((int32_t)(end2 - pos) / 20);
            uint32_t remcnt = count - tail2;
            uint32_t cur = end2;
            if (remcnt != 0) {
                uint32_t k = remcnt;
                do {
                    if (cur != 0) Copy5Dwords(cur, value);
                    cur += 20u;
                    k -= 1u;
                } while (k != 0);
            }

            uint32_t end3 = self->end;
            uint32_t fill = pos;
            if (fill != end3) {
                do {
                    Copy5Dwords(fill, value);
                    fill += 20u;
                } while (fill != end3);
            }

            uint32_t newend = self->end + nbytes;
            self->end = newend;
            return newend;
        } else {
            if (count == 0) {
                return low_product;
            }

            uint32_t nbytes = count * 20u;
            uint32_t end4 = self->end;
            uint32_t s = end4 - nbytes;
            uint32_t d = end4;
            while (s != end4) {
                if (d != 0) Copy5Dwords(d, s);
                s += 20u;
                d += 20u;
            }

            uint32_t end5 = self->end;
            uint32_t s2 = end5 - nbytes;
            uint32_t d2 = end5;
            if (pos != s2) {
                do {
                    s2 -= 20u;
                    d2 -= 20u;
                    Copy5Dwords(d2, s2);
                } while (s2 != pos);
            }

            uint32_t fill_end = pos + nbytes;
            uint32_t cur = pos;
            if (cur != fill_end) {
                do {
                    Copy5Dwords(cur, value);
                    cur += 20u;
                } while (cur != fill_end);
            }

            self->end += nbytes;
            return cur;
        }
    }
}
