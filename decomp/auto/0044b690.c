#include "../decomp.h"

/* vector<char>-style container: insert one byte at position pos, returning pointer to it */
typedef struct CharVec {
    uint32_t field0;   /* 0x00 */
    uint8_t *begin;    /* 0x04 */
    uint8_t *end;      /* 0x08 */
    uint8_t *cap;      /* 0x0c */
} CharVec;
_Static_assert(offsetof(CharVec, field0) == 0 && offsetof(CharVec, begin) == 4 &&
               offsetof(CharVec, end) == 8 && offsetof(CharVec, cap) == 0xc, "CharVec");

GAME_FN(0x44b690, THISCALL, uint8_t *, CharVec_Insert, (CharVec *self, uint8_t *pos, uint8_t *val)) {
    uint32_t end0 = (uint32_t)self->end;
    uint32_t cap0 = (uint32_t)self->cap;
    uint32_t begin0 = (uint32_t)self->begin;
    uint32_t spare = cap0 - end0;
    uint32_t offset = (uint32_t)pos - begin0;

    if (spare >= 1) {
        uint32_t e = end0;
        if (e - (uint32_t)pos >= 1) {
            CALL_THIS(AT_ByteCopy_44b830, self, (uint8_t *)(e - 1), (uint8_t *)e, (uint8_t *)e);
            e = (uint32_t)self->end;
            uint32_t ep = e - 1;
            uint32_t cp = e;
            if ((uint32_t)pos != ep) {
                do {
                    uint8_t dl = *(uint8_t *)(ep - 1);
                    ep--;
                    cp--;
                    *(uint8_t *)cp = dl;
                } while ((uint32_t)pos != ep);
            }
            uint32_t limit = (uint32_t)pos + 1;
            uint32_t p = (uint32_t)pos;
            if (p != limit) {
                do {
                    *(uint8_t *)p = *val;
                    p++;
                } while (p != limit);
            }
        } else {
            CALL_THIS(AT_ByteCopy_44b830, self, pos, (uint8_t *)e, (uint8_t *)((uint32_t)pos + 1));
            e = (uint32_t)self->end;
            uint32_t cnt = (uint32_t)pos - e + 1;
            CALL_THIS(AT_FillByte_44b860, self, (uint8_t *)e, cnt, val);
            e = (uint32_t)self->end;
            uint32_t p = (uint32_t)pos;
            while (p != e) {
                *(uint8_t *)p = *val;
                p++;
            }
        }
        self->end = (uint8_t *)((uint32_t)self->end + 1);
        return (uint8_t *)((uint32_t)self->begin + offset);
    }

    {
        uint32_t sz = end0 - begin0;
        uint32_t add = (begin0 != 0) ? ((sz > 1) ? sz : 1) : 1;
        uint32_t base = (begin0 != 0) ? sz : 0;
        uint32_t rawcap = base + add;
        uint32_t allocsize = ((int32_t)rawcap >= 0) ? rawcap : 0;
        uint8_t *newbuf = (uint8_t *)CALL(new_54a1d0, allocsize);

        uint32_t src = (uint32_t)self->begin;
        uint32_t dst = (uint32_t)newbuf;
        if (src != (uint32_t)pos) {
            do {
                CALL(CopyByteIfNonNull_44b890, dst, src);
                dst++;
                src++;
            } while (src != (uint32_t)pos);
        }
        CALL(CopyByteIfNonNull_44b890, dst, (uint32_t)val);

        uint32_t dst2 = dst + 1;
        uint32_t oldend = (uint32_t)self->end;
        uint32_t src2 = (uint32_t)pos;
        if (src2 != oldend) {
            do {
                CALL(CopyByteIfNonNull_44b890, dst2, src2);
                src2++;
                dst2++;
            } while (src2 != oldend);
        }

        uint32_t oldbegin = (uint32_t)self->begin;
        CALL(sub_54a2d0, oldbegin);

        self->cap = (uint8_t *)((uint32_t)newbuf + rawcap);
        uint32_t ob = (uint32_t)self->begin;
        if (ob == 0) {
            self->begin = newbuf;
            self->end = (uint8_t *)((uint32_t)newbuf + 1);
            return (uint8_t *)((uint32_t)newbuf + offset);
        } else {
            uint32_t oldsz = (uint32_t)self->end - ob;
            self->begin = newbuf;
            self->end = (uint8_t *)((uint32_t)newbuf + oldsz + 1);
            return (uint8_t *)((uint32_t)newbuf + offset);
        }
    }
}
