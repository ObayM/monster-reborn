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

/* std::vector<16-byte element>::insert(pos, n, value) */
GAME_FN(0x4a7c10, THISCALL, void, Vec16_Insert_4a7c10,
        (Vec16Vec *self, uint32_t pos, uint32_t n, uint32_t val))
{
    uint32_t last0 = self->last;
    int32_t spare = ((int32_t)(self->end - last0)) >> 4;

    if ((uint32_t)spare >= n) {
        int32_t count = ((int32_t)(last0 - pos)) >> 4;

        if ((uint32_t)count >= n) {
            /* enough elements after pos: shift tail right, then fill */
            if (n == 0)
                return;

            uint32_t nbytes = n << 4;
            uint32_t src = last0 - nbytes;
            uint32_t dst = last0;

            while (src != last0) {
                if (dst != 0) {
                    *(uint32_t *)(dst + 0)  = *(uint32_t *)(src + 0);
                    *(uint32_t *)(dst + 4)  = *(uint32_t *)(src + 4);
                    *(uint32_t *)(dst + 8)  = *(uint32_t *)(src + 8);
                    *(uint32_t *)(dst + 12) = *(uint32_t *)(src + 12);
                }
                src += 16;
                dst += 16;
            }

            uint32_t s2 = self->last - nbytes;
            uint32_t d2 = self->last;
            if (s2 != pos) {
                do {
                    s2 -= 16;
                    d2 -= 16;
                    *(uint32_t *)(d2 + 0)  = *(uint32_t *)(s2 + 0);
                    *(uint32_t *)(d2 + 4)  = *(uint32_t *)(s2 + 4);
                    *(uint32_t *)(d2 + 8)  = *(uint32_t *)(s2 + 8);
                    *(uint32_t *)(d2 + 12) = *(uint32_t *)(s2 + 12);
                } while (s2 != pos);
            }

            uint32_t fill_end = nbytes + pos;
            uint32_t p = pos;
            if (p != fill_end) {
                do {
                    uint32_t v = val;
                    *(uint32_t *)(p + 0)  = *(uint32_t *)(v + 0);
                    *(uint32_t *)(p + 4)  = *(uint32_t *)(v + 4);
                    *(uint32_t *)(p + 8)  = *(uint32_t *)(v + 8);
                    *(uint32_t *)(p + 12) = *(uint32_t *)(v + 12);
                    p += 16;
                } while (p != fill_end);
            }

            self->last = self->last + nbytes;
            return;
        } else {
            /* insertion extends past the current end */
            uint32_t nbytes = n << 4;
            uint32_t dst = pos + nbytes;

            if (pos != last0) {
                uint32_t src = pos;
                uint32_t d = dst;
                while (src != last0) {
                    if (d != 0) {
                        *(uint32_t *)(d + 0)  = *(uint32_t *)(src + 0);
                        *(uint32_t *)(d + 4)  = *(uint32_t *)(src + 4);
                        *(uint32_t *)(d + 8)  = *(uint32_t *)(src + 8);
                        *(uint32_t *)(d + 12) = *(uint32_t *)(src + 12);
                    }
                    src += 16;
                    d += 16;
                }
            }

            uint32_t last_cur = self->last;
            uint32_t cnt = ((int32_t)(last_cur - pos)) >> 4;
            uint32_t extra = n - cnt;
            uint32_t d = last_cur;

            if (extra != 0) {
                do {
                    if (d != 0) {
                        *(uint32_t *)(d + 0)  = *(uint32_t *)(val + 0);
                        *(uint32_t *)(d + 4)  = *(uint32_t *)(val + 4);
                        *(uint32_t *)(d + 8)  = *(uint32_t *)(val + 8);
                        *(uint32_t *)(d + 12) = *(uint32_t *)(val + 12);
                    }
                    d += 16;
                    extra--;
                } while (extra != 0);
            }

            uint32_t fill_end = self->last;
            uint32_t p = pos;
            if (p != fill_end) {
                do {
                    *(uint32_t *)(p + 0)  = *(uint32_t *)(val + 0);
                    *(uint32_t *)(p + 4)  = *(uint32_t *)(val + 4);
                    *(uint32_t *)(p + 8)  = *(uint32_t *)(val + 8);
                    *(uint32_t *)(p + 12) = *(uint32_t *)(val + 12);
                    p += 16;
                } while (p != fill_end);
            }

            self->last = self->last + nbytes;
            return;
        }
    } else {
        /* reallocate */
        uint32_t first0 = self->first;
        uint32_t size;
        uint32_t max_ns;

        if (first0 == 0) {
            size = 0;
            max_ns = n;
        } else {
            size = ((int32_t)(last0 - first0)) >> 4;
            max_ns = (n < size) ? size : n;
        }

        uint32_t newcap = size + max_ns;
        uint32_t alloc_count = ((int32_t)newcap >= 0) ? newcap : 0;
        uint32_t alloc_bytes = alloc_count << 4;
        uint32_t newbuf = CALL_CDECL(0x54a1d0, alloc_bytes);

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

        uint32_t p = dst;
        uint32_t rem = n;
        if (n != 0) {
            do {
                if (p != 0) {
                    *(uint32_t *)(p + 0)  = *(uint32_t *)(val + 0);
                    *(uint32_t *)(p + 4)  = *(uint32_t *)(val + 4);
                    *(uint32_t *)(p + 8)  = *(uint32_t *)(val + 8);
                    *(uint32_t *)(p + 12) = *(uint32_t *)(val + 12);
                }
                p += 16;
                rem--;
            } while (rem != 0);
        }

        uint32_t old_last = self->last;
        uint32_t nbytes = n << 4;
        uint32_t suffix_dst = dst + nbytes;

        if (pos != old_last) {
            uint32_t s = pos;
            uint32_t d = suffix_dst;
            while (s != old_last) {
                if (d != 0) {
                    *(uint32_t *)(d + 0)  = *(uint32_t *)(s + 0);
                    *(uint32_t *)(d + 4)  = *(uint32_t *)(s + 4);
                    *(uint32_t *)(d + 8)  = *(uint32_t *)(s + 8);
                    *(uint32_t *)(d + 12) = *(uint32_t *)(s + 12);
                }
                s += 16;
                d += 16;
            }
        }

        uint32_t old_first_call = self->first;
        CALL_CDECL(0x54a2d0, old_first_call);

        uint32_t first_after = self->first;
        uint32_t newcap_saved = newcap;
        uint32_t newbuf_saved = newbuf;

        self->end = newbuf_saved + (newcap_saved << 4);

        if (first_after == 0) {
            self->first = newbuf_saved;
            self->last = newbuf_saved + (n << 4);
        } else {
            uint32_t old_last_after = self->last;
            self->first = newbuf_saved;
            uint32_t newsize = (((int32_t)(old_last_after - first_after)) >> 4) + n;
            self->last = newbuf_saved + (newsize << 4);
        }
    }
}
