#include "../decomp.h"

/* vector<8-byte element>::insert(pos, n, const T& val): fill-insert of n copies */
GAME_FN(0x45bdf0, THISCALL, void, Vector_InsertOwned, (char *self, char *pos, uint32_t n, char *val)) {
    char *end = FIELD(char *, self, 8);
    if ((uint32_t)((FIELD(int32_t, self, 0xc) - (int32_t)end) >> 3) < n) {
        char *begin = FIELD(char *, self, 4);
        uint32_t grow;
        int32_t size, total, alloc;
        char *nb, *d, *s;
        if (begin == 0 || !(n < (uint32_t)(((int32_t)end - (int32_t)begin) >> 3)))
            grow = n;
        else
            grow = (uint32_t)(((int32_t)end - (int32_t)begin) >> 3);
        if (begin == 0) size = 0;
        else size = ((int32_t)end - (int32_t)begin) >> 3;
        total = (int32_t)grow + size;
        alloc = total < 0 ? 0 : total;
        nb = (char *)CALL(Mem_Alloc, alloc * 8);
        d = nb;
        for (s = FIELD(char *, self, 4); s != pos; s += 8) {
            CALL(AutoPtr_MoveConstruct, d, s);
            d += 8;
        }
        {
            char *f = d;
            uint32_t c;
            for (c = n; c != 0; c--) {
                CALL(AutoPtr_MoveConstruct, f, val);
                f += 8;
            }
        }
        {
            char *t = d + n * 8;
            char *e = FIELD(char *, self, 8);
            for (s = pos; s != e; s += 8) {
                CALL(AutoPtr_MoveConstruct, t, s);
                t += 8;
            }
        }
        {
            char *e = FIELD(char *, self, 8);
            for (s = FIELD(char *, self, 4); s != e; s += 8)
                CALL(ThreadTable_FreeSlot, s);
        }
        CALL(Mem_Free, FIELD(char *, self, 4));
        FIELD(char *, self, 0xc) = nb + total * 8;
        begin = FIELD(char *, self, 4);
        if (begin == 0) {
            FIELD(char *, self, 4) = nb;
            FIELD(char *, self, 8) = nb + n * 8;
            return;
        }
        {
            int32_t cnt = (((int32_t)FIELD(char *, self, 8) - (int32_t)begin) >> 3) + (int32_t)n;
            FIELD(char *, self, 4) = nb;
            FIELD(char *, self, 8) = nb + cnt * 8;
        }
        return;
    }
    if ((uint32_t)(((int32_t)end - (int32_t)pos) >> 3) < n) {
        char *s, *d = pos + n * 8;
        int32_t cnt;
        char *e;
        for (s = pos; s != end; s += 8) {
            CALL(AutoPtr_MoveConstruct, d, s);
            d += 8;
        }
        e = FIELD(char *, self, 8);
        cnt = (int32_t)n - (((int32_t)e - (int32_t)pos) >> 3);
        for (; cnt != 0; cnt--) {
            CALL(AutoPtr_MoveConstruct, e, val);
            e += 8;
        }
        e = FIELD(char *, self, 8);
        for (s = pos; s != e; s += 8)
            CALL(AutoPtr_TakeBytes, s, val);
    } else {
        uint32_t n8;
        char *e, *s, *d, *lim;
        if (n == 0) return;
        n8 = n * 8;
        d = end;
        for (s = end - n8; s != end; s += 8) {
            CALL(AutoPtr_MoveConstruct, d, s);
            d += 8;
        }
        e = FIELD(char *, self, 8);
        s = e - n8;
        if (pos != s) {
            do {
                s -= 8;
                e -= 8;
                CALL(AutoPtr_TakeBytes, e, s);
            } while (s != pos);
        }
        lim = pos + n8;
        for (s = pos; s != lim; s += 8) {
            if (s != val) {
                uint32_t p1 = FIELD(uint32_t, s, 4);
                uint32_t p2 = FIELD(uint32_t, val, 4);
                if (p1 == p2) {
                    FIELD(uint8_t, s, 0) = FIELD(uint8_t, val, 0);
                    FIELD(uint8_t, val, 0) = 0;
                } else {
                    if (FIELD(uint8_t, s, 0) != 0)
                        CALL(Mem_Free, p1);
                    FIELD(uint8_t, s, 0) = FIELD(uint8_t, val, 0);
                    p2 = FIELD(uint32_t, val, 4);
                    FIELD(uint8_t, val, 0) = 0;
                    FIELD(uint32_t, s, 4) = p2;
                }
            }
        }
        FIELD(uint32_t, self, 8) = FIELD(uint32_t, self, 8) + n8;
        return;
    }
    FIELD(uint32_t, self, 8) = FIELD(uint32_t, self, 8) + n * 8;
}
