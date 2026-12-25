#include "../decomp.h"

/* vector<16-byte element>::insert(pos, n, const &value): fill-insert of n copies */
GAME_FN(0x41ea20, THISCALL, void, Vector_InsertCardViews, (uint32_t this_, uint32_t pos, uint32_t n, uint32_t val)) {
    uint32_t end = FIELD(uint32_t, this_, 8);
    if (n <= (uint32_t)(((int32_t)(FIELD(uint32_t, this_, 0xc) - end)) >> 4)) {
        if (n <= (uint32_t)(((int32_t)(end - pos)) >> 4)) {
            if (n != 0) {
                uint32_t dst = end;
                uint32_t src = end - n * 16;
                uint32_t e, s, p, q;
                while (src != end) {
                    CALL(SharedRef_CopyCardView, dst, src);
                    dst += 16;
                    src += 16;
                }
                e = FIELD(uint32_t, this_, 8);
                s = e - n * 16;
                while (pos != s) {
                    s -= 16;
                    e -= 16;
                    if (e != s) {
                        CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, e, 0), 4), e);
                        if (FIELD(uint32_t, s, 8) != 0) {
                            FIELD(uint32_t, e, 8) = s;
                            FIELD(uint32_t, e, 0xc) = FIELD(uint32_t, s, 0xc);
                            FIELD(uint32_t, FIELD(uint32_t, s, 0xc), 8) = e;
                            FIELD(uint32_t, s, 0xc) = e;
                        }
                        FIELD(uint32_t, e, 4) = FIELD(uint32_t, s, 4);
                    }
                }
                p = pos;
                q = pos + n * 16;
                while (p != q) {
                    if (p != val) {
                        CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, p, 0), 4), p);
                        if (FIELD(uint32_t, val, 8) != 0) {
                            FIELD(uint32_t, p, 8) = val;
                            FIELD(uint32_t, p, 0xc) = FIELD(uint32_t, val, 0xc);
                            FIELD(uint32_t, FIELD(uint32_t, val, 0xc), 8) = p;
                            FIELD(uint32_t, val, 0xc) = p;
                        }
                        FIELD(uint32_t, p, 4) = FIELD(uint32_t, val, 4);
                    }
                    p += 16;
                }
                FIELD(uint32_t, this_, 8) = FIELD(uint32_t, this_, 8) + n * 16;
            }
            return;
        } else {
            uint32_t dst = pos + n * 16;
            uint32_t p = pos;
            uint32_t e, cnt, stop;
            while (p != end) {
                CALL(SharedRef_CopyCardView, dst, p);
                dst += 16;
                p += 16;
            }
            e = FIELD(uint32_t, this_, 8);
            cnt = n - (uint32_t)(((int32_t)(e - pos)) >> 4);
            while (cnt != 0) {
                CALL(SharedRef_CopyCardView, e, val);
                e += 16;
                cnt--;
            }
            stop = FIELD(uint32_t, this_, 8);
            p = pos;
            while (p != stop) {
                CALL(SharedRef_Assign, p, val);
                p += 16;
            }
            FIELD(uint32_t, this_, 8) = FIELD(uint32_t, this_, 8) + n * 16;
            return;
        }
    } else {
        uint32_t begin = FIELD(uint32_t, this_, 4);
        uint32_t m, sz, total, alloc, nb, p, d, e;
        int32_t t;
        m = n;
        if (begin != 0) {
            uint32_t cur = (uint32_t)(((int32_t)(end - begin)) >> 4);
            if (!(n < cur)) m = n; else m = cur;
        }
        if (begin == 0) sz = 0;
        else sz = (uint32_t)(((int32_t)(end - begin)) >> 4);
        total = m + sz;
        t = (int32_t)total;
        if (t < 0) t = 0;
        alloc = CALL(Mem_Alloc, (uint32_t)t << 4);
        nb = alloc;
        d = alloc;
        for (p = FIELD(uint32_t, this_, 4); p != pos; p += 16) {
            CALL(SharedRef_CopyCardView, d, p);
            d += 16;
        }
        {
            uint32_t f = d;
            uint32_t c = n;
            while (c != 0) {
                CALL(SharedRef_CopyCardView, f, val);
                f += 16;
                c--;
            }
        }
        d = n * 16 + d;
        e = FIELD(uint32_t, this_, 8);
        for (p = pos; p != e; p += 16) {
            CALL(SharedRef_CopyCardView, d, p);
            d += 16;
        }
        e = FIELD(uint32_t, this_, 8);
        for (p = FIELD(uint32_t, this_, 4); p != e; p += 16) {
            CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, p, 0), 0), p, 0);
        }
        CALL(Mem_Free, FIELD(uint32_t, this_, 4));
        begin = FIELD(uint32_t, this_, 4);
        FIELD(uint32_t, this_, 0xc) = total * 16 + nb;
        if (begin != 0) {
            FIELD(uint32_t, this_, 4) = nb;
            FIELD(uint32_t, this_, 8) = ((uint32_t)(((int32_t)(FIELD(uint32_t, this_, 8) - begin)) >> 4) + n) * 16 + nb;
            return;
        }
        FIELD(uint32_t, this_, 4) = nb;
        FIELD(uint32_t, this_, 8) = n * 16 + nb;
        return;
    }
}
