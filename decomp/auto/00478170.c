#include "../decomp.h"

/* vector<SharedRef-like, 16 bytes>::insert(pos, n, value) fill-insert */
GAME_FN(0x478170, THISCALL, void, Vector_InsertBadgeRefs, (uint8_t *self, uint8_t *pos, uint32_t n, uint8_t *val)) {
    uint8_t *end = FIELD(uint8_t *, self, 8);
    if ((uint32_t)((int32_t)(FIELD(uint8_t *, self, 0xc) - end) >> 4) >= n) {
        if ((uint32_t)((int32_t)(end - pos) >> 4) >= n) {
            if (n != 0) {
                uint32_t bytes = n << 4;
                uint8_t *src = end - bytes;
                uint8_t *dst = end;
                uint8_t *d, *s;
                while (src != end) {
                    CALL(SharedRef_CopyBadge, dst, src);
                    src += 16;
                    dst += 16;
                }
                d = FIELD(uint8_t *, self, 8);
                s = d - bytes;
                while (pos != s) {
                    s -= 16;
                    d -= 16;
                    if (d != s) {
                        CALL_THIS(FIELD(uint32_t, FIELD(uint8_t *, d, 0), 4), d);
                        if (FIELD(uint32_t, s, 8) != 0) {
                            FIELD(uint8_t *, d, 8) = s;
                            FIELD(uint8_t *, d, 0xc) = FIELD(uint8_t *, s, 0xc);
                            FIELD(uint8_t *, FIELD(uint8_t *, s, 0xc), 8) = d;
                            FIELD(uint8_t *, s, 0xc) = d;
                        }
                        FIELD(uint32_t, d, 4) = FIELD(uint32_t, s, 4);
                    }
                }
                {
                    uint8_t *p = pos;
                    uint8_t *lim = pos + bytes;
                    while (p != lim) {
                        if (p != val) {
                            CALL_THIS(FIELD(uint32_t, FIELD(uint8_t *, p, 0), 4), p);
                            if (FIELD(uint32_t, val, 8) != 0) {
                                FIELD(uint8_t *, p, 8) = val;
                                FIELD(uint8_t *, p, 0xc) = FIELD(uint8_t *, val, 0xc);
                                FIELD(uint8_t *, FIELD(uint8_t *, val, 0xc), 8) = p;
                                FIELD(uint8_t *, val, 0xc) = p;
                            }
                            FIELD(uint32_t, p, 4) = FIELD(uint32_t, val, 4);
                        }
                        p += 16;
                    }
                }
                FIELD(uint8_t *, self, 8) = FIELD(uint8_t *, self, 8) + bytes;
            }
            return;
        } else {
            uint32_t bytes = n << 4;
            uint8_t *dst = pos + bytes;
            uint8_t *p;
            uint8_t *e;
            uint32_t cnt;
            for (p = pos; p != end; p += 16) {
                CALL(SharedRef_CopyBadge, dst, p);
                dst += 16;
            }
            e = FIELD(uint8_t *, self, 8);
            cnt = n - (uint32_t)((int32_t)(e - pos) >> 4);
            while (cnt != 0) {
                CALL(SharedRef_CopyBadge, e, val);
                e += 16;
                cnt--;
            }
            e = FIELD(uint8_t *, self, 8);
            for (p = pos; p != e; p += 16) {
                CALL(SharedRef_Assign, p, val);
            }
            FIELD(uint8_t *, self, 8) = FIELD(uint8_t *, self, 8) + bytes;
            return;
        }
    } else {
        uint8_t *begin = FIELD(uint8_t *, self, 4);
        uint32_t big = n;
        int32_t oldsize, newcap, alloc;
        uint8_t *mem, *d, *p, *e;
        uint32_t cnt;
        if (begin != 0) {
            uint32_t sz = (uint32_t)((int32_t)(end - begin) >> 4);
            if (n < sz) big = sz;
        }
        if (begin == 0) oldsize = 0;
        else oldsize = (int32_t)(end - begin) >> 4;
        newcap = (int32_t)big + oldsize;
        alloc = newcap < 0 ? 0 : newcap;
        mem = (uint8_t *)CALL(Mem_Alloc, (uint32_t)alloc << 4);
        d = mem;
        for (p = FIELD(uint8_t *, self, 4); p != pos; p += 16) {
            CALL(SharedRef_CopyBadge, d, p);
            d += 16;
        }
        {
            uint8_t *f = d;
            for (cnt = n; cnt != 0; cnt--) {
                CALL(SharedRef_CopyBadge, f, val);
                f += 16;
            }
        }
        d = d + (n << 4);
        e = FIELD(uint8_t *, self, 8);
        for (p = pos; p != e; p += 16) {
            CALL(SharedRef_CopyBadge, d, p);
            d += 16;
        }
        e = FIELD(uint8_t *, self, 8);
        for (p = FIELD(uint8_t *, self, 4); p != e; p += 16) {
            CALL_THIS(FIELD(uint32_t, FIELD(uint8_t *, p, 0), 0), p, 0);
        }
        CALL(Mem_Free, FIELD(uint32_t, self, 4));
        begin = FIELD(uint8_t *, self, 4);
        FIELD(uint8_t *, self, 0xc) = mem + ((uint32_t)newcap << 4);
        if (begin != 0) {
            uint32_t sz = (uint32_t)((int32_t)(FIELD(uint8_t *, self, 8) - begin) >> 4);
            FIELD(uint8_t *, self, 4) = mem;
            FIELD(uint8_t *, self, 8) = mem + ((sz + n) << 4);
            return;
        }
        FIELD(uint8_t *, self, 4) = mem;
        FIELD(uint8_t *, self, 8) = mem + (n << 4);
        return;
    }
}
