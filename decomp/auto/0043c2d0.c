#include "../decomp.h"

/* vector<uint32_t>::_Insert_n(pos, n, const value*): inserts n copies of *val at pos; layout: first 0x04, last 0x08, end 0x0c */
GAME_FN(0x43c2d0, THISCALL, void, Vector_InsertN_43c2d0, (uint32_t *self, uint32_t *pos, uint32_t n, uint32_t *val)) {
    uint32_t *first = (uint32_t *)FIELD(uint32_t, self, 4);
    uint32_t *last = (uint32_t *)FIELD(uint32_t, self, 8);
    uint32_t *endcap = (uint32_t *)FIELD(uint32_t, self, 0xc);

    if ((uint32_t)(((int32_t)((uint8_t *)endcap - (uint8_t *)last)) >> 2) >= n) {
        if ((uint32_t)(((int32_t)((uint8_t *)last - (uint8_t *)pos)) >> 2) < n) {
            uint32_t *src = pos;
            uint32_t *dst = pos + n;
            if (pos != last) {
                do {
                    if (dst) *dst = *src;
                    src++; dst++;
                } while (src != last);
            }
            last = (uint32_t *)FIELD(uint32_t, self, 8);
            {
                uint32_t cnt = n - (uint32_t)(((int32_t)((uint8_t *)last - (uint8_t *)pos)) >> 2);
                if (cnt != 0) {
                    do {
                        if (last) *last = *val;
                        last++;
                        cnt--;
                    } while (cnt != 0);
                }
            }
            {
                uint32_t *lim = (uint32_t *)FIELD(uint32_t, self, 8);
                uint32_t *p = pos;
                while (p != lim) {
                    *p = *val;
                    p++;
                }
            }
            FIELD(uint32_t, self, 8) = FIELD(uint32_t, self, 8) + n * 4;
            return;
        }
        if (n != 0) {
            uint32_t bytes = n << 2;
            uint32_t *src = (uint32_t *)((uint8_t *)last - bytes);
            uint32_t *dst = last;
            while (src != last) {
                if (dst) *dst = *src;
                src++; dst++;
            }
            {
                uint32_t *cur = (uint32_t *)FIELD(uint32_t, self, 8);
                uint32_t *s = (uint32_t *)((uint8_t *)cur - bytes);
                uint32_t *d = cur;
                if (pos != s) {
                    do {
                        uint32_t v = s[-1];
                        s--;
                        d--;
                        *d = v;
                    } while (s != pos);
                }
            }
            {
                uint32_t *lim = (uint32_t *)((uint8_t *)pos + bytes);
                uint32_t *p = pos;
                if (pos != lim) {
                    do {
                        *p = *val;
                        p++;
                    } while (p != lim);
                }
            }
            FIELD(uint32_t, self, 8) = FIELD(uint32_t, self, 8) + bytes;
        }
        return;
    }

    {
        uint32_t grow;
        int32_t size, total, alloc;
        uint32_t *nb, *cur, *out, *o2;
        uint32_t *old;

        if (first != 0) {
            uint32_t sz = (uint32_t)(((int32_t)((uint8_t *)last - (uint8_t *)first)) >> 2);
            grow = (n < sz) ? sz : n;
        } else {
            grow = n;
        }
        if (first == 0) size = 0;
        else size = ((int32_t)((uint8_t *)last - (uint8_t *)first)) >> 2;
        total = size + (int32_t)grow;
        alloc = total;
        if (total < 0) alloc = 0;
        nb = (uint32_t *)CALL_CDECL(0x54a1d0, (uint32_t)alloc * 4);

        out = nb;
        cur = (uint32_t *)FIELD(uint32_t, self, 4);
        while (cur != pos) {
            if (out) *out = *cur;
            cur++; out++;
        }
        o2 = out;
        {
            uint32_t c = n;
            while (c != 0) {
                if (o2) *o2 = *val;
                o2++;
                c--;
            }
        }
        last = (uint32_t *)FIELD(uint32_t, self, 8);
        {
            uint32_t *d = out + n;
            if (pos != last) {
                uint32_t *s = pos;
                do {
                    if (d) *d = *s;
                    s++; d++;
                } while (s != last);
            }
        }
        old = (uint32_t *)FIELD(uint32_t, self, 4);
        CALL_CDECL(0x54a2d0, old);
        FIELD(uint32_t, self, 0xc) = (uint32_t)(nb + total);
        old = (uint32_t *)FIELD(uint32_t, self, 4);
        if (old == 0) {
            FIELD(uint32_t, self, 4) = (uint32_t)nb;
            FIELD(uint32_t, self, 8) = (uint32_t)(nb + n);
            return;
        }
        FIELD(uint32_t, self, 4) = (uint32_t)nb;
        FIELD(uint32_t, self, 8) = (uint32_t)(nb + ((((int32_t)(FIELD(uint32_t, self, 8) - (uint32_t)old)) >> 2) + (int32_t)n));
    }
}
