#include "../decomp.h"

/* std::vector<char>::_Insert_n(pos, n, &value): this+4 = first, this+8 = last, this+0xc = end of storage */
GAME_FN(0x45bc20, THISCALL, void, Vector_InsertN_45bc20, (uint8_t *self, uint8_t *pos, uint32_t n, uint8_t *val)) {
    uint8_t *last = FIELD(uint8_t *, self, 8);
    uint8_t *p, *q;
    if (n <= (uint32_t)(FIELD(uint8_t *, self, 0xc) - last)) {
        if ((uint32_t)(last - pos) < n) {
            uint8_t *d = pos + n;
            if (pos != last) {
                q = d - n;
                do {
                    if (d) *d = *q;
                    d++; q++;
                } while (q != last);
            }
            p = FIELD(uint8_t *, self, 8);
            {
                uint32_t c = (uint32_t)(pos - p) + n;
                while (c) {
                    if (p) *p = *val;
                    p++; c--;
                }
            }
            p = FIELD(uint8_t *, self, 8);
            for (; pos != p; pos++) *pos = *val;
        } else {
            if (n == 0) return;
            uint8_t *d = last;
            for (q = last - n; q != last; q++) {
                if (d) *d = *q;
                d++;
            }
            p = FIELD(uint8_t *, self, 8);
            q = p - n;
            while (pos != q) {
                p--;
                *p = q[-1];
                q--;
            }
            p = pos + n;
            for (; pos != p; pos++) *pos = *val;
        }
        FIELD(uint32_t, self, 8) += n;
        return;
    }
    {
        uint8_t *oldfirst = FIELD(uint8_t *, self, 4);
        int32_t len, total, alloc;
        uint8_t *nb, *d, *s;
        uint32_t c;
        if (oldfirst == 0 || (uint32_t)(last - oldfirst) <= n) len = (int32_t)n;
        else len = (int32_t)(last - oldfirst);
        total = (oldfirst == 0 ? 0 : (int32_t)(last - oldfirst)) + len;
        alloc = total < 0 ? 0 : total;
        nb = (uint8_t *)CALL_CDECL(0x54a1d0, alloc);
        d = nb;
        for (s = FIELD(uint8_t *, self, 4); s != pos; s++) {
            if (d) *d = *s;
            d++;
        }
        for (c = n; c != 0; c--) {
            if (d) *d = *val;
            d++;
        }
        {
            uint8_t *lst = FIELD(uint8_t *, self, 8);
            uint8_t *e = d;
            if (pos != lst) {
                s = pos;
                do {
                    if (e) *e = *s;
                    e++; s++;
                } while (s != lst);
            }
        }
        CALL_CDECL(0x54a2d0, FIELD(uint8_t *, self, 4));
        FIELD(uint8_t *, self, 0xc) = nb + total;
        oldfirst = FIELD(uint8_t *, self, 4);
        if (oldfirst != 0) {
            FIELD(uint8_t *, self, 4) = nb;
            FIELD(uint8_t *, self, 8) = nb + (FIELD(uint8_t *, self, 8) - oldfirst) + n;
            return;
        }
        FIELD(uint8_t *, self, 4) = nb;
        FIELD(uint8_t *, self, 8) = nb + n;
    }
}
